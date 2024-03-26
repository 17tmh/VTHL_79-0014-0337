#ifndef HS2DOUT_H_
#define HS2DOUT_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define OUTPUTNUMBER_MAX 7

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

void Hs2DOut_Init();
void Hs2DOut_Write(uint8_t outputNumber, bool value);
void Hs2DOut_Update();
void Hs2DOut_Reset();

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT0_SET()
{
    HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT0_RESET()
{
    HAL_GPIO_WritePin(DOUT0_GPIO_Port, DOUT0_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT0_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT0_GPIO_Port, DOUT0_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT1_SET()
{
    HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT1_RESET()
{
    HAL_GPIO_WritePin(DOUT1_GPIO_Port, DOUT1_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT1_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT1_GPIO_Port, DOUT1_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT2_SET()
{
    HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT2_RESET()
{
    HAL_GPIO_WritePin(DOUT2_GPIO_Port, DOUT2_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT2_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT2_GPIO_Port, DOUT2_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT3_SET()
{
    HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT3_RESET()
{
    HAL_GPIO_WritePin(DOUT3_GPIO_Port, DOUT3_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT3_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT3_GPIO_Port, DOUT3_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT4_SET()
{
    HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT4_RESET()
{
    HAL_GPIO_WritePin(DOUT4_GPIO_Port, DOUT4_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT4_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT4_GPIO_Port, DOUT4_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT5_SET()
{
    HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT5_RESET()
{
    HAL_GPIO_WritePin(DOUT5_GPIO_Port, DOUT5_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT5_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT5_GPIO_Port, DOUT5_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT6_SET()
{
    HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT6_RESET()
{
    HAL_GPIO_WritePin(DOUT6_GPIO_Port, DOUT6_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT6_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT6_GPIO_Port, DOUT6_Pin);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT7_SET()
{
    HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, GPIO_PIN_SET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT7_RESET()
{
    HAL_GPIO_WritePin(DOUT7_GPIO_Port, DOUT7_Pin, GPIO_PIN_RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2DOut_DOUT7_TOGGLE()
{
    HAL_GPIO_TogglePin(DOUT7_GPIO_Port, DOUT7_Pin);
}

#endif /* HS2DIGITALOUT_H_ */
