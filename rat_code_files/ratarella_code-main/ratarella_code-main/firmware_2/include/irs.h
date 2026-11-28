/* irs.h */
#ifndef INC_IRS_H_
#define INC_IRS_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern uint16_t thresh_L;
extern uint16_t thresh_F;
extern uint16_t thresh_FL;
extern uint16_t thresh_FR;
extern uint16_t thresh_R;

extern uint16_t leftWallRef;
extern uint16_t rightWallRef;
extern uint16_t frontLeftRef;
extern uint16_t frontRightRef;

typedef enum {
    IR_LEFT = 0,
    IR_FRONT_LEFT = 1,
    IR_FRONT_RIGHT = 2,
    IR_RIGHT = 3
} IR;

uint16_t readIR(IR ir);
typedef struct {
    uint16_t left;
    uint16_t front_left;
    uint16_t front_right;
    uint16_t right;
    uint8_t wall_left;
    uint8_t wall_front;
    uint8_t wall_right;
} SensorReadings;
SensorReadings senseWalls(void);

#ifdef __cplusplus
}
#endif

#endif