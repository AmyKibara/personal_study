/* pid.h */
#ifndef INC_PID_H_
#define INC_PID_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void resetPID(void);
void updatePID(void);
void setPIDGoalD(int16_t distance);
void setPIDGoalA(int16_t angle);
int8_t PIDdone(void); 

int16_t getDistanceError(void);
int16_t getAngleError(void);

#ifdef __cplusplus
}
#endif

#endif /* INC_PID_H_ */