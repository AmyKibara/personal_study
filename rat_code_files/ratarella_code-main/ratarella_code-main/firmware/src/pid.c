#include "pid.h"
#include "encoders.h"
#include "motors.h"
#include "irs.h"
#include <stdlib.h>

extern uint16_t leftWallRef, rightWallRef;
extern uint16_t frontLeftRef, frontRightRef;
// PID Constants (TUNE THESE!)
float Kp_dist = 0.9f, Kd_dist = 1.1f;
float Kp_angle = 5.0f, Kd_angle = 1.2f;
float Kp_wall = 0.008f;//ir gain

int16_t target_dist = 0, target_angle = 0;
int16_t p_dist_err = 0, p_angl_err = 0;
int16_t stability_counter = 0;

int16_t getDistanceError(void) {
    int32_t left  = getLeftEncoderCounts();
    int32_t right = getRightEncoderCounts();
    int16_t cur_d = (left + right) / 2;
    return target_dist - cur_d;
}

int16_t getAngleError(void) {
    int32_t left  = getLeftEncoderCounts();
    int32_t right = getRightEncoderCounts();
    int16_t cur_a = left - right;
    return target_angle - cur_a;
}

void setPIDGoalD(int16_t d) { target_dist = d; p_dist_err = d; stability_counter = 0; }
void setPIDGoalA(int16_t a) { target_angle = a; p_angl_err = a; stability_counter = 0; }

// Returns 1 the moment the mouse crosses the target threshold, ignoring stability
int8_t PIDNearTarget(void) { 
    return (abs(p_dist_err) < 40 && abs(p_angl_err) < 40); 
}

int8_t PIDdone(void) { return (stability_counter > 50); }

void updatePID(void) {
    // Get current state
    int32_t left = getLeftEncoderCounts();
    int32_t right = getRightEncoderCounts();
    
    int16_t cur_d = (left + right) / 2;
    int16_t cur_a = left - right; // Difference in ticks represents heading

    // Calculate Error
    int16_t d_err = target_dist - cur_d;
    int16_t a_err = target_angle - cur_a;

    //Wall centering
    int16_t wall_error = 0;
    uint16_t left_ir = readIR(IR_LEFT);
    uint16_t right_ir = readIR(IR_RIGHT);

    // Only try to center if walls are actually there (above threshold)
    if (left_ir > WALL_THRESHOLD && right_ir > WALL_THRESHOLD) {
        // If left_ir is BIGGER than reference, we are too close to the left. This creates a positive error to steer the robot right
        wall_error = (left_ir - leftWallRef) - (right_ir - rightWallRef);
    }else if (left_ir > WALL_THRESHOLD) {
        // Single Wall (Left): Stay at the calibrated distance from the left wall
        wall_error = (left_ir - leftWallRef) * 2; 
    } 
    else if (right_ir > WALL_THRESHOLD) {
        // Single Wall (Right): Stay at the calibrated distance from the right wall
        wall_error = -(right_ir - rightWallRef) * 2;
    }

    // PD Logic (Distance)
    float p_d = (d_err * Kp_dist) + ((d_err - p_dist_err) * Kd_dist);
    
    // PD Logic (Angle)  
    // It keeps the mouse from drifting left/right.
    float p_a = (a_err * Kp_angle) + ((a_err - p_angl_err) * Kd_angle) + (wall_error * Kp_wall);

    // Save error for next D term
    p_dist_err = d_err; 
    p_angl_err = a_err;

    //Output and Clamping
    float left_pwm = (p_d + p_a)/1000.0f;// Scale down for PWM range
    float right_pwm = (p_d - p_a)/1000.0f;// Scale down for PWM range

    float max_speed = 0.8f; // Bump this to 60% for testing
    if (left_pwm > max_speed) left_pwm = max_speed;
    if (left_pwm < -max_speed) left_pwm = -max_speed;
    if (right_pwm > max_speed) right_pwm = max_speed;
    if (right_pwm < -max_speed) right_pwm = -max_speed;

    setMotorLPWM(left_pwm);
    setMotorRPWM(right_pwm);
    // Stability Check
    // Increase the tolerance slightly for high speeds (e.g., 20-30 ticks)
    if (abs(d_err) < 30 && abs(a_err) < 15) {
        stability_counter++;
    } else {
        stability_counter = 0;
    }
}

void resetPID(void) {
    resetEncoders();
    target_dist = 0;
    target_angle = 0;
    p_dist_err = 0;
    p_angl_err = 0;
    stability_counter = 0;
    setMotorLPWM(0);
    setMotorRPWM(0);
}