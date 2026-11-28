#include "pid.h"
#include "encoders.h"
#include "motors.h"
#include <stdlib.h>

// PID Constants (TUNE THESE!)
float Kp_dist = 0.5f, Kd_dist = 0.5f;
float Kp_angle = 0.0f, Kd_angle = 0.0f;

int16_t target_dist = 0, target_angle = 0;
int16_t p_dist_err = 0, p_angl_err = 0;
int16_t stability_counter = 0;

void setPIDGoalD(int16_t d) { target_dist = d; stability_counter = 0; }
void setPIDGoalA(int16_t a) { target_angle = a; stability_counter = 0; }

int8_t PIDdone(void) { return (stability_counter > 50); }

void updatePID(void) {
    int16_t cur_d = (getLeftEncoderCounts() + getRightEncoderCounts()) / 2;
    int16_t cur_a = getLeftEncoderCounts() - getRightEncoderCounts();

    int16_t d_err = target_dist - cur_d;
    int16_t a_err = target_angle - cur_a;

    float p_d = (d_err * Kp_dist) + ((d_err - p_dist_err) * Kd_dist);
    float p_a = (a_err * Kp_angle) + ((a_err - p_angl_err) * Kd_angle);

    float left_pwm = p_d + p_a;
    float right_pwm = p_d - p_a;

    // CLAMPING: Prevent values from exceeding your Timer Period (e.g., 1000)
    if (left_pwm > 1000) left_pwm = 1000;
    if (left_pwm < -1000) left_pwm = -1000;
    if (right_pwm > 1000) right_pwm = 1000;
    if (right_pwm < -1000) right_pwm = -1000;

    setMotorLPWM((int16_t)left_pwm);
    setMotorRPWM((int16_t)right_pwm);

    p_dist_err = d_err; p_angl_err = a_err;

    if (abs(d_err) < 20 && abs(a_err) < 10) stability_counter++;
    else stability_counter = 0;
}

void resetPID(void) {
    target_dist = 0;
    target_angle = 0;
    p_dist_err = 0;
    p_angl_err = 0;
    stability_counter = 0;
}
