#ifndef __MAIN_H
#define __MAIN_H

#include "stm32g0xx_hal.h"

void Error_Handler(void);

#define RS232_TX_Pin       GPIO_PIN_9
#define RS232_TX_GPIO_Port GPIOA
#define RS232_RX_Pin       GPIO_PIN_10
#define RS232_RX_GPIO_Port GPIOA

#define PGOOD_Pin       GPIO_PIN_12
#define PGOOD_GPIO_Port GPIOA

#endif /* __MAIN_H */
