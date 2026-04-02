#ifndef __RING_BUFFER_H__
#define __RING_BUFFER_H__

#include <stdint.h>
#include <stdbool.h>

#define RING_BUFFER_SIZE 2048

typedef struct {
    uint8_t  buffer[RING_BUFFER_SIZE];
    volatile uint16_t head;   /* 写入位置 */
    volatile uint16_t tail;   /* 读取位置 */
} RingBuffer;

void     rb_init     (RingBuffer *rb);
bool     rb_write    (RingBuffer *rb, uint8_t byte);
bool     rb_read     (RingBuffer *rb, uint8_t *byte);
uint16_t rb_write_buf(RingBuffer *rb, const uint8_t *data, uint16_t len);
uint16_t rb_read_buf (RingBuffer *rb, uint8_t *data, uint16_t len);
uint16_t rb_read_line(RingBuffer *rb, char *data, uint16_t max_len);
uint16_t rb_get_bytes(RingBuffer *rb);
uint16_t rb_get_empty(RingBuffer *rb);

#endif
