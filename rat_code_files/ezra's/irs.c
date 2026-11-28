#include "main.h"
#include "irs.h"
#include "delay.h"
#include <stdio.h>          // for printf
#include <string.h>         // for memset

extern ADC_HandleTypeDef hadc1;

// Default thresholds – will be overwritten by calibrateIRs()
uint16_t thresh_L = 1280;
uint16_t thresh_F = 600;
uint16_t thresh_R = 1150;

// ── Raw ADC read ──
static uint16_t analogRead(uint32_t channel) {
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = channel;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_15CYCLES;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) return 0;
    HAL_ADC_Start(&hadc1);
    uint16_t val = 0;
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
        val = HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);
    return val;
}

// Ambient‑subtracted reading
uint16_t readIR(IR ir) {
    uint16_t emitterPin, receiverChannel;
    switch (ir) {
        case IR_LEFT_45:
            emitterPin = LeftEmitter_Pin;
            receiverChannel = ADC_CHANNEL_4;
            break;
        case IR_FRONT_LEFT:
            emitterPin = FrontLeftEmitter_Pin;
            receiverChannel = ADC_CHANNEL_5;
            break;
        case IR_FRONT_RIGHT:
            emitterPin = FrontRightEmitter_Pin;
            receiverChannel = ADC_CHANNEL_6;
            break;
        case IR_RIGHT_45:
            emitterPin = RightEmitter_Pin;
            receiverChannel = ADC_CHANNEL_7;
            break;
        default:
            return 0;
    }

    // Read ambient light first
    uint16_t ambient = analogRead(receiverChannel);

    // Turn on emitter
    HAL_GPIO_WritePin(GPIOB, emitterPin, GPIO_PIN_SET);
    delayMicroseconds(60);               // allow sensor to stabilise

    // Read reflected signal
    uint16_t active = analogRead(receiverChannel);

    // Turn off emitter
    HAL_GPIO_WritePin(GPIOB, emitterPin, GPIO_PIN_RESET);

    return (active > ambient) ? (active - ambient) : 0;
}

uint16_t getFrontDistance(void) {
    return (readIR(IR_FRONT_LEFT) + readIR(IR_FRONT_RIGHT)) / 2;
}

// ── Button helper for calibration ──
static void waitButtonPress(void) {
    // Wait for press (low)
    while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET);
    HAL_Delay(50);
    // Wait for release (high)
    while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_RESET);
    HAL_Delay(50);
}

// ── Calibration (needs a wall at 90 mm) ──
void calibrateIRs(void) {
    const uint8_t SAMPLES = 20;

    printf("\n--- IR CALIBRATION ---\n");
    printf("Remove all obstacles from the sensors.\n");
    printf("Press the button when ready...\n");
    waitButtonPress();

    // 1. No‑wall averages
    uint32_t sum[4] = {0};
    for (uint8_t i = 0; i < SAMPLES; i++) {
        sum[0] += readIR(IR_LEFT_45);
        sum[1] += readIR(IR_FRONT_LEFT);
        sum[2] += readIR(IR_FRONT_RIGHT);
        sum[3] += readIR(IR_RIGHT_45);
        delayMicroseconds(2000);
    }
    uint16_t no_wall_L  = sum[0] / SAMPLES;
    uint16_t no_wall_FL = sum[1] / SAMPLES;
    uint16_t no_wall_FR = sum[2] / SAMPLES;
    uint16_t no_wall_R  = sum[3] / SAMPLES;

    printf("Now place a wall exactly 90 mm from each sensor.\n");
    printf("Press the button when ready...\n");
    waitButtonPress();

    // 2. Wall‑present (90 mm) averages
    memset(sum, 0, sizeof(sum));
    for (uint8_t i = 0; i < SAMPLES; i++) {
        sum[0] += readIR(IR_LEFT_45);
        sum[1] += readIR(IR_FRONT_LEFT);
        sum[2] += readIR(IR_FRONT_RIGHT);
        sum[3] += readIR(IR_RIGHT_45);
        delayMicroseconds(2000);
    }
    uint16_t wall_L  = sum[0] / SAMPLES;
    uint16_t wall_FL = sum[1] / SAMPLES;
    uint16_t wall_FR = sum[2] / SAMPLES;
    uint16_t wall_R  = sum[3] / SAMPLES;

    // 3. Set thresholds as midpoints
    thresh_L = (no_wall_L + wall_L) / 2;
    thresh_F = ((no_wall_FL + no_wall_FR) / 2 + (wall_FL + wall_FR) / 2) / 2; // averaged front
    thresh_R = (no_wall_R + wall_R) / 2;

    printf("Calibration complete.\n");
    printf("Thresholds: L=%u, F=%u, R=%u\n\n", thresh_L, thresh_F, thresh_R);
}

// ── Look‑Up Table definition (REPLACE with your measured data) ──
// These are example values – YOU MUST FILL THEM FROM YOUR OWN MEASUREMENTS.
// The tables must be sorted by ADC value in ascending order.
const IR_CalPoint cal_L[] = {
    { 980, 200},
    {1180, 160},
    {1420, 130},
    {1680, 100},
    {1980,  80},
    {2380,  60},
    {2880,  40},
    {3180,  20}
};
const uint8_t cal_size_L = sizeof(cal_L) / sizeof(cal_L[0]);

const IR_CalPoint cal_FL[] = {
    { 980, 200},
    {1180, 160},
    {1420, 130},
    {1680, 100},
    {1980,  80},
    {2380,  60},
    {2880,  40},
    {3180,  20}
};
const uint8_t cal_size_FL = sizeof(cal_FL) / sizeof(cal_FL[0]);

const IR_CalPoint cal_FR[] = {
    { 980, 200},
    {1180, 160},
    {1420, 130},
    {1680, 100},
    {1980,  80},
    {2380,  60},
    {2880,  40},
    {3180,  20}
};
const uint8_t cal_size_FR = sizeof(cal_FR) / sizeof(cal_FR[0]);

const IR_CalPoint cal_R[] = {
    { 980, 200},
    {1180, 160},
    {1420, 130},
    {1680, 100},
    {1980,  80},
    {2380,  60},
    {2880,  40},
    {3180,  20}
};
const uint8_t cal_size_R = sizeof(cal_R) / sizeof(cal_R[0]);

// ── Interpolation ──
// Returns distance along the optical axis in mm.
// 300 = no wall (or reading too low).
static uint16_t interpolateADC(uint16_t adc, const IR_CalPoint table[], uint8_t size) {
    if (size == 0) return 300;

    // Reading above the highest calibration → very close
    if (adc >= table[size - 1].adc) return table[size - 1].dist_mm;

    // Reading below the lowest calibration → no wall
    if (adc <= table[0].adc) return 300;

    // Find the two surrounding points
    for (uint8_t i = 0; i < size - 1; i++) {
        if (adc >= table[i].adc && adc <= table[i + 1].adc) {
            uint16_t d1 = table[i].dist_mm;
            uint16_t d2 = table[i + 1].dist_mm;
            uint16_t a1 = table[i].adc;
            uint16_t a2 = table[i + 1].adc;
            if (a2 == a1) return d1;
            // Linear mapping: d = d1 + (adc - a1)*(d2 - d1)/(a2 - a1)
            return d1 + (uint16_t)((uint32_t)(adc - a1) * (d2 - d1) / (a2 - a1));
        }
    }
    // Should never reach here
    return 300;
}

uint16_t irDistanceOpticalMM(IR ir) {
    uint16_t adc = readIR(ir);
    switch (ir) {
        case IR_LEFT_45:      return interpolateADC(adc, cal_L, cal_size_L);
        case IR_FRONT_LEFT:   return interpolateADC(adc, cal_FL, cal_size_FL);
        case IR_FRONT_RIGHT:  return interpolateADC(adc, cal_FR, cal_size_FR);
        case IR_RIGHT_45:     return interpolateADC(adc, cal_R, cal_size_R);
        default:              return 300;
    }
}