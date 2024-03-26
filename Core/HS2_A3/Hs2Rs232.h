#ifndef HS2RS232_H_
#define HS2RS232_H_

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

extern UART_HandleTypeDef huart1;

void Hs2Rs232_Init(void);
void Hs2Rs232_DeInit(void);
bool Hs2Rs232_IsInitialized();
void Hs2Rs232_TransmitString(uint8_t buffer[]);
void Hs2Rs232_TransmitData(uint8_t* data, uint16_t size);

__attribute__((always_inline)) __STATIC_INLINE bool Hs2Rs232_TxHasByteToSend()
{
    return !(huart1.Instance->ISR & USART_ISR_TXE_TXFNF);
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2Rs232_TxIsCompleted()
{
    return (huart1.Instance->ISR & USART_ISR_TC);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2Rs232_TxWriteDataRegister(uint8_t data)
{
    huart1.Instance->TDR = data;
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2Rs232_RxHasByteToRead()
{
    return (huart1.Instance->ISR & USART_ISR_RXNE_RXFNE);
}

__attribute__((always_inline)) __STATIC_INLINE uint8_t Hs2Rs232_RxReadDataRegister()
{
    return huart1.Instance->RDR;
}

__attribute__((always_inline)) __STATIC_INLINE bool Hs2Rs232_RxGotOverrun()
{
    return (huart1.Instance->ISR & USART_ISR_ORE);
}

__attribute__((always_inline)) __STATIC_INLINE void Hs2Rs232_RxClearOverrun()
{
    huart1.Instance->ICR |= USART_ICR_ORECF;
}

#endif /* HS2RS232_H_ */
