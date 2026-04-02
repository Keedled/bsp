#ifndef __UART_DEVICE_H__
#define __UART_DEVICE_H__

#include "main.h"
#include "ring_buffer.h"
#include <stdint.h>

typedef struct {
    UART_HandleTypeDef *huart;  /* HAL UART handle */
    RingBuffer tx_buffer;       /* TX buffer: task write, ISR read */
    RingBuffer rx_buffer;       /* RX buffer: ISR write, task read */
    uint8_t tx_byte;            /* Current TX byte for IT send */
    uint8_t rx_byte;            /* Current RX byte for IT receive */
} UartDevice;

/* Init device and start interrupt receive */
void uart_init(UartDevice *dev, UART_HandleTypeDef *huart);

/* Send up to len bytes, return actually queued bytes */
uint16_t uart_send(UartDevice *dev, const uint8_t *data, uint16_t len);

/* Receive up to len bytes from RX buffer, return actually read bytes */
uint16_t uart_recv(UartDevice *dev, uint8_t *data, uint16_t len);

/* Receive up to len bytes from RX buffer, return actually read bytes The unit of time limit is ms.*/
uint16_t uart_recv_TL(UartDevice *dev, uint8_t *data, uint16_t len,uint16_t timeout);

/* Read one complete line ending with '\n', return copied bytes */
uint16_t uart_recv_line(UartDevice *dev, char *buf, uint16_t buf_len);

/* Read one complete line ending with '\n', return copied bytes The unit of time limit is ms.*/
uint16_t uart_recv_line_TL(UartDevice *dev, char *buf, uint16_t buf_len,uint16_t timeout);

/* Return the current RX buffered byte count */
uint16_t uart_available(UartDevice *dev);

/* Call in HAL_UART_TxCpltCallback */
void uart_tx_isr(UartDevice *dev);

/* Call in HAL_UART_RxCpltCallback */
void uart_rx_isr(UartDevice *dev);

#endif
