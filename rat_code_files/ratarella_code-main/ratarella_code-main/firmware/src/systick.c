/*
 * systick.c
 */

#include "main.h"
#include "pid.h"
#include "encoders.h"

void SysTickFunction(void) {
	updateEncoders();
    updatePID();
	if (getRightEncoderCounts() > 31000 || getLeftEncoderCounts() > 31000
			|| getRightEncoderCounts() < -31000 || getLeftEncoderCounts() < -31000) {
		int16_t difference = getRightEncoderCounts() - getLeftEncoderCounts();
		resetEncoders();
		TIM1->CNT = (int16_t) difference;
	}
}
