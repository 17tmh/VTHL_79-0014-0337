#ifndef __MAIN_H
#define __MAIN_H

#include "stm32g0xx_hal.h"

void Error_Handler(void);

#define DIN0_Pin                GPIO_PIN_0
#define DIN0_GPIO_Port          GPIOA
#define DIN1_Pin                GPIO_PIN_1
#define DIN1_GPIO_Port          GPIOA
#define DIN2_Pin                GPIO_PIN_2
#define DIN2_GPIO_Port          GPIOA
#define DIN3_Pin                GPIO_PIN_3
#define DIN3_GPIO_Port          GPIOA
#define DIN4_Pin                GPIO_PIN_4
#define DIN4_GPIO_Port          GPIOA
#define DIN5_Pin                GPIO_PIN_5
#define DIN5_GPIO_Port          GPIOA
#define DOUT0_Pin               GPIO_PIN_1
#define DOUT0_GPIO_Port         GPIOB
#define DOUT1_Pin               GPIO_PIN_2
#define DOUT1_GPIO_Port         GPIOB
#define BOOST1_Pin              GPIO_PIN_10
#define BOOST1_GPIO_Port        GPIOB
#define BOOST2_Pin              GPIO_PIN_11
#define BOOST2_GPIO_Port        GPIOB
#define BOOST3_Pin              GPIO_PIN_12
#define BOOST3_GPIO_Port        GPIOB
#define N_ENABLEBOOST_Pin       GPIO_PIN_13
#define N_ENABLEBOOST_GPIO_Port GPIOB
#define RS232_TX_Pin            GPIO_PIN_9
#define RS232_TX_GPIO_Port      GPIOA
#define RS232_RX_Pin            GPIO_PIN_10
#define RS232_RX_GPIO_Port      GPIOA
#define PGOOD_Pin               GPIO_PIN_12
#define PGOOD_GPIO_Port         GPIOA
#define DIP_VAL1_Pin            GPIO_PIN_0
#define DIP_VAL1_GPIO_Port      GPIOD
#define DIP_VAL2_Pin            GPIO_PIN_1
#define DIP_VAL2_GPIO_Port      GPIOD
#define DIP_VAL4_Pin            GPIO_PIN_2
#define DIP_VAL4_GPIO_Port      GPIOD
#define DIP_VAL8_Pin            GPIO_PIN_3
#define DIP_VAL8_GPIO_Port      GPIOD
#define DOUT2_Pin               GPIO_PIN_3
#define DOUT2_GPIO_Port         GPIOB
#define DOUT3_Pin               GPIO_PIN_4
#define DOUT3_GPIO_Port         GPIOB
#define DOUT4_Pin               GPIO_PIN_5
#define DOUT4_GPIO_Port         GPIOB
#define DOUT5_Pin               GPIO_PIN_6
#define DOUT5_GPIO_Port         GPIOB
#define DOUT6_Pin               GPIO_PIN_7
#define DOUT6_GPIO_Port         GPIOB
#define DOUT7_Pin               GPIO_PIN_8
#define DOUT7_GPIO_Port         GPIOB
#define BOOST0_Pin              GPIO_PIN_9
#define BOOST0_GPIO_Port        GPIOB

#endif /* __MAIN_H */
