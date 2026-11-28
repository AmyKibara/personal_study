#include "motors.h"

// Deadzone: Minimum power to actually make the wheels turn (Tune this!)
#define MOTOR_DEADZONE 0.08f 

float limitPWM(float pwm) {
    if(pwm > PWM_MAX) return PWM_MAX;
    if(pwm < -PWM_MAX) return -PWM_MAX;
    return pwm;
}

void setMotorLPWM(float pwm) {
    float limited = limitPWM(pwm);
    
    // Apply deadzone compensation
    if (limited > 0.01f) limited += MOTOR_DEADZONE;
    else if (limited < -0.01f) limited -= MOTOR_DEADZONE;

    if (limited >= 0) {
        TIM4->CCR1 = 0; // Clear reverse first
        TIM4->CCR2 = (uint32_t)(limited * MAX_TIMER_COUNTS);
    } else {
        TIM4->CCR2 = 0; // Clear forward first
        TIM4->CCR1 = (uint32_t)(-limited * MAX_TIMER_COUNTS);
    }
}

void setMotorRPWM(float pwm) {
    float limited = limitPWM(pwm);
    
    if (limited > 0.01f) limited = limitPWM(limited + MOTOR_DEADZONE);
    else if (limited < -0.01f) limited = limitPWM(limited - MOTOR_DEADZONE);

    if (limited >= 0) {
        TIM4->CCR4 = 0; // Clear reverse first
        TIM4->CCR3 = (uint32_t)(limited * MAX_TIMER_COUNTS);
    } else {
        TIM4->CCR3 = 0; // Clear forward first
        TIM4->CCR4 = (uint32_t)(-limited * MAX_TIMER_COUNTS);
    }
}

void resetMotors(void) {
    TIM4->CCR1 = 0;
    TIM4->CCR2 = 0;
    TIM4->CCR3 = 0;
    TIM4->CCR4 = 0;
}