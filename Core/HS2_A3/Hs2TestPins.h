/*
Check out
Doc/TestPins/TestPins1.png
Doc/TestPins/TestPins2.png
to locate the test pins of HS2-A3
*/

#ifndef HS2TESTPINS_H_
#define HS2TESTPINS_H_

#include "stm32g0xx_hal.h"

#define TEST0_Pin       GPIO_PIN_0
#define TEST0_GPIO_Port GPIOF
#define TEST1_Pin       GPIO_PIN_1
#define TEST1_GPIO_Port GPIOF

void Hs2TestPins_Init();

__attribute__((always_inline)) __STATIC_INLINE void Hs2TestPins_TEST0_SET()
{
    HAL_GPIO_WritePin(TEST0_GPIO_Port, TEST0_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2TestPins_TEST0_RESET()
{
    HAL_GPIO_WritePin(TEST0_GPIO_Port, TEST0_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2TestPins_TEST0_TOGGLE()
{
    HAL_GPIO_TogglePin(TEST0_GPIO_Port, TEST0_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2TestPins_TEST1_SET()
{
    HAL_GPIO_WritePin(TEST1_GPIO_Port, TEST1_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2TestPins_TEST1_RESET()
{
    HAL_GPIO_WritePin(TEST1_GPIO_Port, TEST1_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2TestPins_TEST1_TOGGLE()
{
    HAL_GPIO_TogglePin(TEST1_GPIO_Port, TEST1_Pin);
}

#endif /* HS2TESTPINS_H_ */
