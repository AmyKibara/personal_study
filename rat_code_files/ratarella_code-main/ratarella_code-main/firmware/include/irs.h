/* irs.h */
#ifndef INC_IRS_H_
#define INC_IRS_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WALL_THRESHOLD 600

typedef enum {
    IR_LEFT = 0,
    IR_FRONT_LEFT = 1,
    IR_FRONT_RIGHT = 2,
    IR_RIGHT = 3
} IR;

uint16_t readIR(IR ir);

#ifdef __cplusplus
}
#endif

#endif