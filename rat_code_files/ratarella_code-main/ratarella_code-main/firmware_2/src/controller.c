#include "controller.h"
#include "pid.h"
#include "main.h"
#include <stdlib.h>          // for abs()
#include "motors.h"


#define TICKS_PER_CELL 1364 
#define TICKS_PER_90_DEG 580

// Tolerance for completion (ticks)
#define DIST_TOLERANCE      80
#define ANGLE_TOLERANCE     120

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
float ARC_RATIO = 0.75f;

void arcTurnRight() {
    resetPID();
    setPIDGoalD((uint16_t)(TICKS_PER_CELL * ARC_RATIO));
    setPIDGoalA(TICKS_PER_90_DEG); 
    waitForMotionComplete(2000);
}
void arcTurnLeft() {
    resetPID();
    setPIDGoalD((uint16_t)(TICKS_PER_CELL * ARC_RATIO));
    setPIDGoalA(-TICKS_PER_90_DEG); 
    waitForMotionComplete(2000);
}

void executeMove(int turnDiff){
    if (turnDiff == 0) {
        move(1); // Straight
    } 
    else if (turnDiff == 1) {
        arcTurnRight();
        move(1);
    } 
    else if (turnDiff == 3) {
        arcTurnLeft();
        move(1);
    } 
    else if (turnDiff == 2) {
        turn(2); // 180 deg U-turn
        move(1);
    }
}
