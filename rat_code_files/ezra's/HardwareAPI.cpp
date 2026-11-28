/*
 * HardwareAPI.cpp
 * 
 * Implementation of the Hardware API.
 */

#include "HardwareAPI.h"
#include <stdio.h>   // for printf

// ======================================================================
// --- SENSORS ---
// ======================================================================

bool API::wallFront() {
    // Use the enum you defined in irs.h
    uint16_t leftFrontVal = readIR(IR_FRONT_LEFT);
    uint16_t rightFrontVal = readIR(IR_FRONT_RIGHT);
    return (leftFrontVal > WALL_THRESHOLD_FRONT) || (rightFrontVal > WALL_THRESHOLD_FRONT);
}

bool API::wallLeft() {
    return (readIR(IR_LEFT) > WALL_THRESHOLD_LEFT);
}

bool API::wallRight() {
    return (readIR(IR_RIGHT) > WALL_THRESHOLD_RIGHT);
}

// ======================================================================
// --- MOVEMENT ---
// ======================================================================

void API::moveForward() {
    // move(1) comes from your controller.c
    // It should handle the PID logic to move exactly one maze cell (e.g. 18cm)
    move(1);
}

void API::turnRight() {
    // turn(1) comes from your controller.c
    // It should handle the PID logic to rotate right exactly 90 degrees
    turn(1);
}

void API::turnLeft() {
    // turn(-1) comes from your controller.c
    // It should handle the PID logic to rotate left exactly 90 degrees
    turn(-1);
}

// ======================================================================
// --- SIMULATOR STUBS ---
// ======================================================================
// These existed for the MMS Simulator. On real hardware, they do nothing,
// but we must define them so the C++ algorithms don't throw "undefined" errors.

void API::setText(int x, int y, const char* text) {
    // Hardware has no screen, do nothing.
}

void API::setWall(int x, int y, char dir) {
    // Do nothing.
}

void API::setColor(int x, int y, char color) {
    // Do nothing.
}

void API::log(const char* text) {
     printf("%s\r\n", text);   // Now logs will appear on your serial monitor
}