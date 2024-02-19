#ifndef RS232_H_h
#define RS232_H_h

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

extern UART_HandleTypeDef huart1;

void Rs232_Init(void);
void Rs232_Transmit(uint8_t buffer[]);
void Rs232_MirrorInputLoop();

__attribute__((always_inline)) __STATIC_INLINE bool Rs232_CanWriteNextByteForTx()
{
    return (huart1.Instance->ISR & USART_ISR_TXE_TXFNF) != 0;
}

__attribute__((always_inline)) __STATIC_INLINE bool Rs232_TxIsCompleted()
{
    return (huart1.Instance->ISR & USART_ISR_TC) != 0;
}

__attribute__((always_inline)) __STATIC_INLINE void Rs232_TxWriteDataRegister(uint8_t data)
{
    huart1.Instance->TDR = data;
}

__attribute__((always_inline)) __STATIC_INLINE bool Rs232_RxHasByteToRead()
{
    return (huart1.Instance->ISR & USART_ISR_RXNE_RXFNE) != 0;
}

__attribute__((always_inline)) __STATIC_INLINE uint8_t Rs232_RxReadDataRegister()
{
    return huart1.Instance->RDR;
}

__attribute__((always_inline)) __STATIC_INLINE bool Rs232_RxGotOverrun()
{
    return (huart1.Instance->ISR & USART_ISR_ORE) != 0;
}

#endif /* RS232_H_h */
