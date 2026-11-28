/*
 * systick.c
 */

#include "main.h"
#include "pid.h"
#include "encoders.h"

// Import our new safety flag
extern volatile uint8_t system_ready;

void SysTickFunction(void) {
    
    // --- SAFETY CHECK ---
    // If the hardware hasn't been initialized by main() yet, do nothing!
    if (!system_ready) return; 

    updateEncoders();
    updatePID();
    
    if (getRightEncoderCounts() > 31000 || getLeftEncoderCounts() > 31000
            || getRightEncoderCounts() < -31000 || getLeftEncoderCounts() < -31000) {
        int16_t difference = getRightEncoderCounts() - getLeftEncoderCounts();
        resetEncoders();
        TIM1->CNT = (int16_t) difference;
    }
}