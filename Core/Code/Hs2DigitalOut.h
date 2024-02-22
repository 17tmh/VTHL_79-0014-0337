#ifndef HS2DIGITALOUT_H_
#define HS2DIGITALOUT_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define OUTPUTNUMBER_MAX 7
#define BOOSTNUMBER_MAX  4

#define DOUT0_Pin       GPIO_PIN_1
#define DOUT0_GPIO_Port GPIOB
#define DOUT1_Pin       GPIO_PIN_2
#define DOUT1_GPIO_Port GPIOB
#define DOUT2_Pin       GPIO_PIN_3
#define DOUT2_GPIO_Port GPIOB
#define DOUT3_Pin       GPIO_PIN_4
#define DOUT3_GPIO_Port GPIOB
#define DOUT4_Pin       GPIO_PIN_5
#define DOUT4_GPIO_Port GPIOB
#define DOUT5_Pin       GPIO_PIN_6
#define DOUT5_GPIO_Port GPIOB
#define DOUT6_Pin       GPIO_PIN_7
#define DOUT6_GPIO_Port GPIOB
#define DOUT7_Pin       GPIO_PIN_8
#define DOUT7_GPIO_Port GPIOB

#define BOOST0_Pin       GPIO_PIN_9
#define BOOST0_GPIO_Port GPIOB
#define BOOST1_Pin       GPIO_PIN_10
#define BOOST1_GPIO_Port GPIOB
#define BOOST2_Pin       GPIO_PIN_11
#define BOOST2_GPIO_Port GPIOB
#define BOOST3_Pin       GPIO_PIN_12
#define BOOST3_GPIO_Port GPIOB

#define N_ENABLEBOOST_Pin       GPIO_PIN_13
#define N_ENABLEBOOST_GPIO_Port GPIOB

typedef enum Level_t_tag
{
    LEVEL_LOW = 0,
    LEVEL_HIGH
} Level_t;

void Hs2DOutInit();
void Hs2DOutUpdate();

void Hs2DOut_SetOutput(uint8_t outputNumber, Level_t level);
void Hs2DOut_SetBoost(uint8_t boostNumber, Level_t level);

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT0_Set()
{
    HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT1_Set()
{
    HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT2_Set()
{
    HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT3_Set()
{
    HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT4_Set()
{
    HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT5_Set()
{
    HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT6_Set()
{
    HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT7_Set()
{
    HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT0_Reset()
{
    HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT1_Reset()
{
    HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT2_Reset()
{
    HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT3_Reset()
{
    HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT4_Reset()
{
    HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT5_Reset()
{
    HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT6_Reset()
{
    HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_DOUT7_Reset()
{
    HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, RESET);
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

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST_Enable()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST_Disable()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, SET);
}

#endif /* HS2DIGITALOUT_H_ */
