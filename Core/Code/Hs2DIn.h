#ifndef HS2DIGITALIN_H_
#define HS2DIGITALIN_H_

#include <inttypes.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define INPUTNUMBER_MAX 5

#define DIN0_Pin       GPIO_PIN_0
#define DIN0_GPIO_Port GPIOA
#define DIN1_Pin       GPIO_PIN_1
#define DIN1_GPIO_Port GPIOA
#define DIN2_Pin       GPIO_PIN_2
#define DIN2_GPIO_Port GPIOA
#define DIN3_Pin       GPIO_PIN_3
#define DIN3_GPIO_Port GPIOA
#define DIN4_Pin       GPIO_PIN_4
#define DIN4_GPIO_Port GPIOA
#define DIN5_Pin       GPIO_PIN_5
#define DIN5_GPIO_Port GPIOA

void Hs2DIn_Init();
void Hs2DIn_Update();
bool Hs2DIn_IsHigh(uint8_t inputNumber);
bool Hs2DIn_RisingEdgeDetected(uint8_t inputNumber);
bool Hs2DIn_FallingEdgeDetected(uint8_t inputNumber);

__attribute__((always_inline)) __STATIC_INLINE bool Hs2_DIN0_Get()
{
    return (bool)HAL_GPIO_ReadPin(DIN0_GPIO_Port, DIN0_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2_DIN1_Get()
{
    return (bool)HAL_GPIO_ReadPin(DIN1_GPIO_Port, DIN1_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2_DIN2_Get()
{
    return (bool)HAL_GPIO_ReadPin(DIN2_GPIO_Port, DIN2_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2_DIN3_Get()
{
    return (bool)HAL_GPIO_ReadPin(DIN3_GPIO_Port, DIN3_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2_DIN4_Get()
{
    return (bool)HAL_GPIO_ReadPin(DIN4_GPIO_Port, DIN4_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2_DIN5_Get()
{
    return (bool)HAL_GPIO_ReadPin(DIN5_GPIO_Port, DIN5_Pin);
}

#endif /* ROTARYSWITCH4BIT_H_ */
