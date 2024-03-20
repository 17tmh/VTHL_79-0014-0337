#ifndef HS2BOOSTOUT_H_
#define HS2BOOSTOUT_H_

#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define BOOSTNUMBER_MAX 3

#define N_ENABLEBOOST_Pin       GPIO_PIN_13
#define N_ENABLEBOOST_GPIO_Port GPIOB

#define BOOST0_Pin       GPIO_PIN_9
#define BOOST0_GPIO_Port GPIOB
#define BOOST1_Pin       GPIO_PIN_10
#define BOOST1_GPIO_Port GPIOB
#define BOOST2_Pin       GPIO_PIN_11
#define BOOST2_GPIO_Port GPIOB
#define BOOST3_Pin       GPIO_PIN_12
#define BOOST3_GPIO_Port GPIOB

void Hs2BoostOut_Init();
void Hs2BoostOut_Write(uint8_t boostNumber, bool value);
void Hs2BoostOut_Update();
void Hs2BoostOut_Reset();

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_ENABLE()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin,
                      GPIO_PIN_RESET); // Inverted logic!
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_DISABLE()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, GPIO_PIN_SET); // Inverted logic!
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST0_SET()
{
    HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST1_SET()
{
    HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST2_SET()
{
    HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST3_SET()
{
    HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST0_RESET()
{
    HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST1_RESET()
{
    HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST2_RESET()
{
    HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2BoostOut_BOOST3_RESET()
{
    HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, GPIO_PIN_RESET);
}

#endif /* HS2BOOSTOUT_H_ */
