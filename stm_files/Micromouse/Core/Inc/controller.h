/*
 * controller.h
 */

#ifndef INC_CONTROLLER_H_
#define INC_CONTROLLER_H_

#include <stdint.h>

void move(int8_t n);
void turn(int8_t n);

// Add arc turn declarations
void arcTurnRight(void);
void arcTurnLeft(void);

#endif /* INC_CONTROLLER_H_ */
