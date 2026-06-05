
// ring_buffer.h
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    uint8_t *buf;       // fixed array pointer
    size_t capacity;    // total slots
    size_t write;        // write index
    size_t read;        // read index
} ringbuf_t;

// Initialize with user-provided fixed array
static inline void ringbuf_init(ringbuf_t *rb, uint8_t *storage, size_t capacity) {
    rb->buf = storage;
    rb->capacity = capacity;
    rb->write = 0;
    rb->read = 0;
}

static inline bool ringbuf_is_empty(const ringbuf_t *rb) {
    return rb->write == rb->read;
}

static inline bool ringbuf_is_full(const ringbuf_t *rb) {
    return ((rb->write + 1) % rb->capacity) == rb->read;
}

// Number of bytes currently stored
static inline size_t ringbuf_size(const ringbuf_t *rb) {
    if (rb->write >= rb->read) return rb->write - rb->read;
    return rb->capacity - (rb->read - rb->write);
}

// Free space remaining
static inline size_t ringbuf_free_space(const ringbuf_t *rb) {
    return rb->capacity - 1 - ringbuf_size(rb); // one slot kept empty
}

// Push one byte; returns false if full (drop-on-full policy)
static inline bool ringbuf_put(ringbuf_t *rb, uint8_t byte) {
    size_t next = (rb->write + 1) % rb->capacity;
    
    // buffer full
    if (next == rb->read) {
        return false; 
    }
    rb->write = (rb->write + 1) % rb->capacity;
    rb->buf[rb->write] = byte;
    return true;
}

// Pop one byte; returns false if empty
static inline bool ringbuf_get(ringbuf_t *rb, uint8_t *out_byte) {
    if (ringbuf_is_empty(rb)) return false;
    
    rb->read = (rb->read + 1) % rb->capacity;
    *out_byte = rb->buf[rb->read];
    return true;
}

// Peek without removing; idx=0 is next item to read
static inline bool ringbuf_peek(const ringbuf_t *rb, size_t idx, uint8_t *out_byte) {
    if (idx >= ringbuf_size(rb)) return false;
    size_t pos = (rb->read + idx) % rb->capacity;
    *out_byte = rb->buf[pos];
    return true;
}

// Clear buffer
static inline void ringbuf_reset(ringbuf_t *rb) {
    rb->write = rb->read = 0;
}
