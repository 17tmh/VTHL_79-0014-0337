#ifndef CODE_HS2BOOST100V_H_
#define CODE_HS2BOOST100V_H_

#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "Level.h"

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

void Hs2Boost100V_Init();
void Hs2Boost100V_Write(uint8_t boostNumber, Level_t level);
void Hs2Boost100V_Update();
void Hs2Boost100V_Reset();

bool Hs2Boost100V_IsReady();

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST_Enable()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, RESET); // Inverted logic!
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST_Disable()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, SET); // Inverted logic!
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST0_Set()
{
    HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST1_Set()
{
    HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST2_Set()
{
    HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST3_Set()
{
    HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST0_Reset()
{
    HAL_GPIO_WritePin(BOOST0_GPIO_Port, BOOST0_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST1_Reset()
{
    HAL_GPIO_WritePin(BOOST1_GPIO_Port, BOOST1_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST2_Reset()
{
    HAL_GPIO_WritePin(BOOST2_GPIO_Port, BOOST2_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST3_Reset()
{
    HAL_GPIO_WritePin(BOOST3_GPIO_Port, BOOST3_Pin, RESET);
}

#endif /* CODE_HS2BOOST100V_H_ */
