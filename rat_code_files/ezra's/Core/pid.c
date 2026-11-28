#include "pid.h"
#include "encoders.h"
#include "motors.h"
#include "irs.h"
#include <stdlib.h>
#include <stdbool.h>

extern uint16_t leftWallRef, rightWallRef;
float Kp_dist = 0.9f, Kd_dist = 1.1f;
float Kp_angle = 5.0f, Kd_angle = 1.2f;
float Kp_wall = 0.008f; 

int16_t target_dist = 0, target_angle = 0;
int16_t p_dist_err = 0, p_angl_err = 0;
int16_t stability_counter = 0;

void setPIDGoalD(int16_t d) { target_dist = d; stability_counter = 0; }
void setPIDGoalA(int16_t a) { target_angle = a; stability_counter = 0; }
int8_t PIDdone(void) { return (stability_counter > 50); }

void updatePID(void) {
    int32_t left = getLeftEncoderCounts();
    int32_t right = getRightEncoderCounts();
    int16_t cur_d = (left + right) / 2;
    int16_t cur_a = left - right;

    int16_t d_err = target_dist - cur_d;
    int16_t a_err = target_angle - cur_a;

    // Wall centering logic for 45-degree sensors
// Replace the old wall_error logic with the new individual thresholds:
    int16_t wall_error = 0;
    //uint16_t left_ir = readIR(IR_LEFT_45);
    //uint16_t right_ir = readIR(IR_RIGHT_45);

    /* bool hasLeftWall = left_ir > WALL_THRESHOLD;
    bool hasRightWall = right_ir > WALL_THRESHOLD;

    if (hasLeftWall && hasRightWall) {
        // Track both walls
        wall_error = (left_ir - leftWallRef) - (right_ir - rightWallRef);
    } else if (hasLeftWall) {
        // Track left wall only
        wall_error = (left_ir - leftWallRef) * 2;
    } else if (hasRightWall) {
        // Track right wall only
        wall_error = -(right_ir - rightWallRef) * 2;
    } */

    float p_d = (d_err * Kp_dist) + ((d_err - p_dist_err) * Kd_dist);
    float p_a = (a_err * Kp_angle) + ((a_err - p_angl_err) * Kd_angle) + (wall_error * Kp_wall);
    //float p_a = (a_err * Kp_angle) + ((a_err - p_angl_err) * Kd_angle); // No wall_error

    p_dist_err = d_err; 
    p_angl_err = a_err;

    setMotorLPWM((p_d + p_a) / 1000.0f);
    setMotorRPWM((p_d - p_a) / 1000.0f);

    if (abs(d_err) < 30 && abs(a_err) < 15) stability_counter++;
    else stability_counter = 0;
}

void resetPID(void) {
    resetEncoders();
    target_dist = 0; target_angle = 0;
    p_dist_err = 0; p_angl_err = 0;
    stability_counter = 0;
    resetMotors();
}