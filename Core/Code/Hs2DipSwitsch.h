#ifndef HS2DIPSWITCH_H_
#define HS2DIPSWITCH_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define DIP_VAL1_Pin       GPIO_PIN_0
#define DIP_VAL1_GPIO_Port GPIOD
#define DIP_VAL2_Pin       GPIO_PIN_1
#define DIP_VAL2_GPIO_Port GPIOD
#define DIP_VAL4_Pin       GPIO_PIN_2
#define DIP_VAL4_GPIO_Port GPIOD
#define DIP_VAL8_Pin       GPIO_PIN_3
#define DIP_VAL8_GPIO_Port GPIOD

void     Hs2DipSwitch_Init();
uint16_t Hs2DipSwitch_GetValueXBit(uint8_t x);

__attribute__((always_inline)) __STATIC_INLINE bool Hs2DipSwitch_DIPVAL1_GET()
{
    return (bool)HAL_GPIO_ReadPin(DIP_VAL1_GPIO_Port, DIP_VAL1_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2DipSwitch_DIPVAL2_GET()
{
    return (bool)HAL_GPIO_ReadPin(DIP_VAL2_GPIO_Port, DIP_VAL2_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2DipSwitch_DIPVAL4_GET()
{
    return (bool)HAL_GPIO_ReadPin(DIP_VAL4_GPIO_Port, DIP_VAL4_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2DipSwitch_DIPVAL8_GET()
{
    return (bool)HAL_GPIO_ReadPin(DIP_VAL8_GPIO_Port, DIP_VAL8_Pin);
}

#endif /* HS2DIPSWITCH_H_ */
