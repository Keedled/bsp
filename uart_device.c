#include "uart_device.h"
#include "ring_buffer.h"
#include <stdint.h>

void uart_init(UartDevice *dev, UART_HandleTypeDef *huart) {
  if ((dev == NULL) || (huart == NULL)) {
    return;
  }

  dev->huart = huart;
  rb_init(&dev->tx_buffer);
  rb_init(&dev->rx_buffer);

  /* Start first interrupt receive */
  HAL_UART_Receive_IT(huart, &dev->rx_byte, 1U);
}

uint16_t uart_send(UartDevice *dev, const uint8_t *data, uint16_t len) {
  uint16_t written;

  if ((dev == NULL) || (dev->huart == NULL) || (data == NULL) || (len == 0U)) {
    return 0U;
  }

  __disable_irq();
  written = rb_write_buf(&dev->tx_buffer, data, len);

  if (written > 0U) {
    /* If UART is idle, manually trigger first TX */
    if (dev->huart->gState == HAL_UART_STATE_READY) {
      uart_tx_isr(dev);
    }
  }
  __enable_irq();
  return written;
}

uint16_t uart_recv(UartDevice *dev, uint8_t *data, uint16_t len) {
  if ((dev == NULL) || (data == NULL) || (len == 0U)) {
    return 0U;
  }

  return rb_read_buf(&dev->rx_buffer, data, len);
}

uint16_t uart_recv_TL(UartDevice *dev, uint8_t *data, uint16_t len,uint16_t timeout){
  if ((dev == NULL) || (data == NULL) || (len == 0U)) {
    return 0U;
  }
  uint16_t count = 0;
  uint32_t start = HAL_GetTick();

  while(count < len){
    if(rb_read(&dev->rx_buffer,&data[count])){
      count ++;
    }
    else{
      if(HAL_GetTick() - start >= timeout){
        break;
      }
      else {
        continue;
      }
    }
  }
  return count;
}

uint16_t uart_recv_line(UartDevice *dev, char *buf, uint16_t buf_len) {
  if ((dev == NULL) || (buf == NULL) || (buf_len == 0U)) {
    return 0U;
  }

  return rb_read_line(&dev->rx_buffer, buf, buf_len);
}

uint16_t uart_recv_line_TL(UartDevice *dev, char *buf, uint16_t buf_len,uint16_t timeout){
  if ((dev == NULL) || (buf == NULL) || (buf_len == 0U)) {
    return 0U;
  }
  uint16_t count = 0;
  uint32_t start = HAL_GetTick();
  while((count = rb_read_line(&dev->rx_buffer, buf, buf_len)) == 0){
    if(HAL_GetTick() - start >= timeout)break;
  }
  return count; 
}

uint16_t uart_available(UartDevice *dev) {
  if (dev == NULL) {
    return 0U;
  }

  return rb_get_bytes(&dev->rx_buffer);
}

void uart_tx_isr(UartDevice *dev) {
  if ((dev == NULL) || (dev->huart == NULL)) {
    return;
  }

  if (rb_read(&dev->tx_buffer, &dev->tx_byte)) {
    /* Keep sending next byte while buffer has data */
    HAL_UART_Transmit_IT(dev->huart, &dev->tx_byte, 1U);
  }
}

void uart_rx_isr(UartDevice *dev) {
  if ((dev == NULL) || (dev->huart == NULL)) {
    return;
  }

  rb_write(&dev->rx_buffer, dev->rx_byte);

  /* Restart receive for next byte */
  HAL_UART_Receive_IT(dev->huart, &dev->rx_byte, 1U);
}
