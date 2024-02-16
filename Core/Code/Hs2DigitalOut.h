#ifndef HS2DIGITALOUT_H_
#define HS2DIGITALOUT_H_

#include <stdint.h>
#include <stdbool.h>

#define OUTPUTNUMBER_MAX 7
#define BOOSTNUMBER_MAX  4

typedef enum Level_t_tag
{
    LEVEL_LOW = 0,
    LEVEL_HIGH
} Level_t;

void Hs2DOutInit();
void Hs2DOutUpdate();

void Hs2DOut_SetOutput(uint8_t outputNumber, Level_t level);
void Hs2DOut_SetBoost(uint8_t boostNumber, Level_t level);
void Hs2DOut_BoostEnable();
void Hs2DOut_BoostDisable();

#endif /* HS2DIGITALOUT_H_ */
