#include "main.h"
#include "encoders.h"

// Extern the timer handles from main.c
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;

static int16_t left_total = 0;
static int16_t right_total = 0;
static uint32_t last_left = 0;
static uint32_t last_right = 0;

void updateEncoders(void) {
    // Get current raw counts from the timer registers
    uint32_t current_left = TIM1->CNT;
    uint32_t current_right = TIM2->CNT;

    /* 
     * Calculate delta (difference). 
     */
    int16_t delta_left = (int16_t)(current_left - last_left);
    int16_t delta_right = (int16_t)(current_right - last_right);

    left_total += delta_left;
    right_total += delta_right;

    last_left = current_left;
    last_right = current_right;
}

int16_t getRightEncoderCounts() { return right_total; }
int16_t getLeftEncoderCounts()  { return left_total; }

void resetEncoders() {
    __HAL_TIM_SET_COUNTER(&htim1, 0);
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    last_left = 0;
    last_right = 0;
    left_total = 0;
    right_total = 0;
}