#include "pid.h"
#include "encoders.h"
#include "motors.h"
#include "irs.h"
#include <stdlib.h>


// PID Constants (TUNE THESE!)
float Kp_dist = 0.9f, Kd_dist = 1.1f;
float Kp_angle = 5.0f, Kd_angle = 1.2f;
float Kp_wall = 0.008f, Kd_wall = 0.002f; //ir gain
float Kp_front = 0.0045f, Kd_front = 0.0035f; // Gain for front IRs

int16_t target_dist = 0, target_angle = 0;
int16_t p_dist_err = 0, p_angl_err = 0;
int16_t stability_counter = 0;
int16_t prev_wall_error = 0;
int16_t prev_front_error = 0;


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
    uint16_t fl_ir = readIR(IR_FRONT_LEFT);
    uint16_t fr_ir = readIR(IR_FRONT_RIGHT);

    int16_t front_error = (int16_t)fl_ir - (int16_t)fr_ir;
    // Only try to center if walls are actually there (above threshold)
    if (left_ir > thresh_L && right_ir > thresh_R) {
        wall_error = (left_ir - leftWallRef) - (right_ir - rightWallRef);
    }else if (left_ir > thresh_L) {
        wall_error = (left_ir - leftWallRef) * 2; 
    } 
    else if (right_ir > thresh_R) {
        wall_error = -(right_ir - rightWallRef) * 2;
    }

    // PD Logic (Distance)
    float p_d = (d_err * Kp_dist) + ((d_err - p_dist_err) * Kd_dist);
    
    
    
    //Wall PD (added to angle term)
    float wall_pd = (wall_error * Kp_wall) + ((wall_error - prev_wall_error) * Kd_wall);
    //Front IR PD (added to distance term)
    float front_pd = (front_error * Kp_front) + ((front_error - prev_front_error) * Kd_front);

    // PD Logic (Angle)  
    // It keeps the mouse from drifting left/right.
    float p_a = (a_err * Kp_angle) + ((a_err - p_angl_err) * Kd_angle) + wall_pd + front_pd;

    uint16_t front_avg = (fl_ir + fr_ir) / 2;
    uint8_t front_detect = (fl_ir > thresh_FL) || (fr_ir > thresh_FR) || (front_avg > thresh_F);
    float bias = (float)(fl_ir - fr_ir)*0.0002f;
    if (front_detect) {
        p_d *= 0.5f;
        if (fl_ir > fr_ir) {
            p_a += bias;
        } else {
            p_a -= bias;
        }
    }
    // Save error for next D term
    p_dist_err = d_err; 
    p_angl_err = a_err;
    prev_wall_error = wall_error;   
    prev_front_error = front_error;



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