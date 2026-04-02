#include "ring_buffer.h"

void rb_init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

bool rb_write(RingBuffer *rb, uint8_t byte)
{
    uint16_t next = (rb->head + 1) % RING_BUFFER_SIZE;
    if (next == rb->tail) {
        return false;
    }
    rb->buffer[rb->head] = byte;
    rb->head = next;
    return true;
}

bool rb_read(RingBuffer *rb, uint8_t *byte)
{
    if (rb->head == rb->tail) {
        return false;
    }
    *byte = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE;
    return true;
}

uint16_t rb_write_buf(RingBuffer *rb, const uint8_t *data, uint16_t len)
{
    uint16_t written = 0;
    for (uint16_t i = 0; i < len; i++) {
        if (!rb_write(rb, data[i])) {
            break;
        }
        written++;
    }
    return written;
}

uint16_t rb_read_buf(RingBuffer *rb, uint8_t *data, uint16_t len)
{
    uint16_t count = 0;
    for (uint16_t i = 0; i < len; i++) {
        if (!rb_read(rb, &data[i])) {
            break;
        }
        count++;
    }
    return count;
}

uint16_t rb_read_line(RingBuffer *rb, char *data, uint16_t max_len)
{
    uint16_t idx;
    bool has_newline = false;
    uint16_t count = 0;
    uint8_t byte;

    if (max_len == 0) {
        return 0;
    }

    /* Only consume when a full line is already buffered. */
    idx = rb->tail;
    while (idx != rb->head) {
        if (rb->buffer[idx] == '\n') {
            has_newline = true;
            break;
        }
        idx = (idx + 1) % RING_BUFFER_SIZE;
    }

    if (!has_newline) {
        data[0] = '\0';
        return 0;
    }

    while (rb_read(rb, &byte)) {
        if (count < (max_len - 1)) {
            data[count++] = (char)byte;
        }
        if (byte == '\n') {
            break;
        }
    }

    data[count] = '\0';
    //this fun's count includes the'\n'
    return count;
}
uint16_t rb_get_bytes(RingBuffer *rb)
{
    return (uint16_t)((rb->head + RING_BUFFER_SIZE - rb->tail) % RING_BUFFER_SIZE);
}

uint16_t rb_get_empty(RingBuffer *rb)
{
    return (uint16_t)((RING_BUFFER_SIZE - 1U) - rb_get_bytes(rb));
}