
#include "ring_buffer_drop.h"
#include <stdio.h>

int main(void) {
    // Capacity must be >= 2 (we keep 1 slot empty to distinguish full/empty)
    static uint8_t storage[16];
    ringbuf_t rb;
    ringbuf_init(&rb, storage, sizeof(storage));

    for (int i = 0; i < 20; ++i) {
        if (!ringbuf_put(&rb, (uint8_t)i)) {
            printf("Drop: %d\n", i);
        }
    }

    uint8_t v;
    while (ringbuf_get(&rb, &v)) {
        printf("%u ", v);
    }
    printf("\n");
    return 0;
}
