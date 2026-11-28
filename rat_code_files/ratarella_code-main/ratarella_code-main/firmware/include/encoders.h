/* encoders.h */
#ifndef INC_ENCODERS_H_
#define INC_ENCODERS_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void updateEncoders(void);
int16_t getRightEncoderCounts(void);
int16_t getLeftEncoderCounts(void);
void resetEncoders(void);

#ifdef __cplusplus
}
#endif

#endif