#include "controller.h"
#include "pid.h"
#include "main.h"
#include <stdlib.h>          // for abs()
#include "motors.h"

#define TICKS_PER_CELL 2500
#define TICKS_PER_90_DEG 1200

void move(int8_t n) {
    setPIDGoalD(n * TICKS_PER_CELL);
    setPIDGoalA(0);

    uint32_t startTime = HAL_GetTick();
    // Safety timeout: 2 seconds per cell
    while (!PIDdone() && (HAL_GetTick() - startTime < 2000 * abs(n))) {
        // PID runs in background interrupt
    }
    resetPID(); // Ensure PID is reset before next command
    resetMotors();
    if (n == 1) HAL_Delay(100);   // Only delay for single-cell moves

}

void turn(int8_t n) {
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
    // Move forward 1 cell WHILE turning 90 degrees right
    setPIDGoalD(1 * TICKS_PER_CELL);
    setPIDGoalA(1 * TICKS_PER_90_DEG);

    uint32_t startTime = HAL_GetTick();
    while (!PIDdone() && (HAL_GetTick() - startTime < 1500)) {}

}
void arcTurnLeft() {
    resetPID();
    // Move forward 1 cell WHILE turning 90 degrees left
    setPIDGoalD(1 * TICKS_PER_CELL);
    setPIDGoalA(-1 * TICKS_PER_90_DEG);  // Negative angle for left turn

    uint32_t startTime = HAL_GetTick();
    while (!PIDdone() && (HAL_GetTick() - startTime < 1500)) {}
    // DO NOT resetMotors() here! Let it carry its momentum into the next cell!
}
