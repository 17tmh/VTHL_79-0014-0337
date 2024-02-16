#ifndef HS2DIGITALIN_H_
#define HS2DIGITALIN_H_

#include <inttypes.h>
#include <stdbool.h>

#define INPUTNUMBER_MAX 5

void Hs2DInInit();
void Hs2DInUpdate();
bool Hs2DIn_IsHigh(uint8_t inputNumber);
bool Hs2DIn_RisingEdgeDetected(uint8_t inputNumber);
bool Hs2DIn_FallingEdgeDetected(uint8_t inputNumber);

#endif /* ROTARYSWITCH4BIT_H_ */
