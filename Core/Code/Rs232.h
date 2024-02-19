#ifndef CODE_UART_H_
#define CODE_UART_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

extern UART_HandleTypeDef huart1;

void uart_init(void);
void uart_transmit_buffer(uint8_t buffer[]);
void uart_mirror_input();

__attribute__((always_inline)) __STATIC_INLINE bool CanWriteNextByteForTx()
{
    return (huart1.Instance->ISR & USART_ISR_TXE_TXFNF) != 0;
}

__attribute__((always_inline)) __STATIC_INLINE bool TxIsCompleted()
{
    return (huart1.Instance->ISR & USART_ISR_TC) != 0;
}

__attribute__((always_inline)) __STATIC_INLINE void TxWriteDataRegister(uint8_t data)
{
    huart1.Instance->TDR = data;
}

__attribute__((always_inline)) __STATIC_INLINE bool RxHasByteToRead()
{
    return (huart1.Instance->ISR & USART_ISR_RXNE_RXFNE) != 0;
}

__attribute__((always_inline)) __STATIC_INLINE uint8_t RxReadDataRegister()
{
    return huart1.Instance->RDR;
}

__attribute__((always_inline)) __STATIC_INLINE bool RxGotOverrun()
{
    return (huart1.Instance->ISR & USART_ISR_ORE) != 0;
}

#endif /* CODE_UART_H_ */
