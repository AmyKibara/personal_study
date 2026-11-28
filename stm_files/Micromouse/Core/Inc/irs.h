/*
 * irs.h
 */

#ifndef INC_IRS_H_
#define INC_IRS_H_
#include <stdint.h>

typedef enum {
    IR_LEFT = 0,
    IR_FRONT_LEFT = 1,
    IR_FRONT_RIGHT = 2,
    IR_RIGHT = 3
} IR;

// Improved sensing: Subtracts ambient light for better accuracy
uint16_t readIR(IR ir);

#endif
