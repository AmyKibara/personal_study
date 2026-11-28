#include "controller.h"
#include "pid.h"
#include "main.h"
#include <stdlib.h>          // for abs()
#include "motors.h"


#define TICKS_PER_CELL 1300 //actual 18cm = 1458; tuned down to 1300 for better accuracy in short moves
#define TICKS_PER_90_DEG 580 //509 for 90 degree turns; tuned up to 580 to compensate for friction and inertia

// Tolerance for completion (ticks)
#define DIST_TOLERANCE      80
#define ANGLE_TOLERANCE     100

static void waitForMotionComplete(uint32_t timeout_ms) {
    uint32_t start = HAL_GetTick();
    while (!PIDdone()) {
        if (HAL_GetTick() - start > timeout_ms) {
            break;   // Timeout – prevents hanging
        }
        HAL_Delay(5);
    }
}


void move(int8_t n) {
    resetPID();
    setPIDGoalD(n * TICKS_PER_CELL);
    setPIDGoalA(0);
    
    uint32_t startTime = HAL_GetTick();
    // Safety timeout: 2 seconds per cell
    while (!PIDdone() && (HAL_GetTick() - startTime < 2000 * abs(n))) {
        // PID runs in background interrupt
    }
    resetMotors();
    if (n == 1) HAL_Delay(100);   // Only delay for single-cell moves
    
}

void turn(int8_t n) {
    //sharp point-turn fallback
    resetPID();
    setPIDGoalD(0);
    setPIDGoalA(n * TICKS_PER_90_DEG);
    
    uint32_t startTime = HAL_GetTick();
    while (!PIDdone() && (HAL_GetTick() - startTime < 1500)) {
        // PID runs in background
    }
    resetMotors();
    HAL_Delay(100);
}

void arcTurnRight() {
    resetPID();
    // Move forward 1 cell WHILE turning 90 degrees right
    setPIDGoalD(1 * TICKS_PER_CELL);
    setPIDGoalA(1 * TICKS_PER_90_DEG); 
    waitForMotionComplete(3000); // 3-second timeout for arc turns
}
void arcTurnLeft() {
    resetPID();
    // Move forward 1 cell WHILE turning 90 degrees left
    setPIDGoalD(1 * TICKS_PER_CELL);
    setPIDGoalA(-1 * TICKS_PER_90_DEG);  // Negative angle for left turn
    waitForMotionComplete(3000); // 3-second timeout for arc turns
}
