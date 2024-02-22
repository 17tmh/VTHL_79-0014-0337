#ifndef CODE_HS2BOOST100V_H_
#define CODE_HS2BOOST100V_H_

#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define N_ENABLEBOOST_Pin       GPIO_PIN_13
#define N_ENABLEBOOST_GPIO_Port GPIOB

void Hs2Boost100V_Init();
bool Hs2Boost100V_IsReady();

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST_Enable()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, RESET);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2_BOOST_Disable()
{
    HAL_GPIO_WritePin(N_ENABLEBOOST_GPIO_Port, N_ENABLEBOOST_Pin, SET);
}

#endif /* CODE_HS2BOOST100V_H_ */
