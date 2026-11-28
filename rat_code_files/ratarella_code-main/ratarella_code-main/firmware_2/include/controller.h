/* controller.h */
#ifndef INC_CONTROLLER_H_
#define INC_CONTROLLER_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void move(int8_t n);
void turn(int8_t n);
void arcTurnRight(void);
void arcTurnLeft(void);
void executeMove(int turnDiff); 

#ifdef __cplusplus
}
#endif

#endif /* INC_CONTROLLER_H_ */