#include "main.h"
#include "irs.h"
#include "delay.h"

uint16_t thresh_L = 1280, thresh_FL = 620, thresh_FR=580, thresh_F = 600, thresh_R = 1150; // Default thresholds
uint16_t leftWallRef = 1280, rightWallRef = 1150, frontLeftRef = 620, frontRightRef = 580; // Default wall references

extern ADC_HandleTypeDef hadc1;

uint16_t analogRead(uint32_t channel) {
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = channel;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_15CYCLES;
    
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) return 0;

    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
        return HAL_ADC_GetValue(&hadc1);
    }
    return 0;
}

uint16_t readIR(IR ir) {
    uint16_t emitterPin, receiverChannel;
    
    switch(ir) {
        case IR_LEFT:        emitterPin = LeftEmitter_Pin;       receiverChannel = ADC_CHANNEL_4; break;
        case IR_FRONT_LEFT:  emitterPin = FrontLeftEmitter_Pin;  receiverChannel = ADC_CHANNEL_5; break;
        case IR_FRONT_RIGHT: emitterPin = FrontRightEmitter_Pin; receiverChannel = ADC_CHANNEL_6; break;
        case IR_RIGHT:       emitterPin = RightEmitter_Pin;      receiverChannel = ADC_CHANNEL_7; break;
        default: return 0;
    }

    // 1. Read Ambient
    uint16_t ambient = analogRead(receiverChannel);

    // 2. Pulse Emitter
    HAL_GPIO_WritePin(GPIOB, emitterPin, GPIO_PIN_SET);
    delayMicroseconds(60); // Rise time for photodiode

    // 3. Read Active
    uint16_t active = analogRead(receiverChannel);

    // 4. Turn off
    HAL_GPIO_WritePin(GPIOB, emitterPin, GPIO_PIN_RESET);

    // 5. Subtract (with floor at 0)
    return (active > ambient) ? (active - ambient) : 0;
}

SensorReadings senseWalls(void){
    SensorReadings s;
    s.left = readIR(IR_LEFT);
    s.front_left = readIR(IR_FRONT_LEFT);
    s.front_right = readIR(IR_FRONT_RIGHT);
    s.right = readIR(IR_RIGHT);
    s.wall_left = (s.left > thresh_L);
    s.wall_right = (s.right > thresh_R);
    uint16_t front_avg = (s.front_left + s.front_right) / 2;
    s.wall_front = (s.front_left > thresh_FL) || (s.front_right > thresh_FR) || (front_avg > thresh_F);
    return s;
}