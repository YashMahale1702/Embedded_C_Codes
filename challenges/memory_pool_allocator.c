#include <stdio.h>
#include <stdint.h>
#include <string.h>

/*
 * Pool configuration:
 * - Total bytes reserved for pool memory
 * - Requested payload bytes per block
 */
#define MEMORY_POOL_SIZE 1024U
#define REQUESTED_BLOCK_SIZE 32U

/*
 * Machine-aware sizing:
 * A free block must at least store one pointer (for free-list linking).
 * So effective block size is max(requested size, pointer size).
 */
#define POINTER_SIZE ((size_t)sizeof(void *))
#define BLOCK_SIZE ((REQUESTED_BLOCK_SIZE < POINTER_SIZE) ? POINTER_SIZE : REQUESTED_BLOCK_SIZE)
#define TOTAL_BLOCKS (MEMORY_POOL_SIZE / BLOCK_SIZE)

/*
 * Union-based block:
 * - next: used only when block is FREE (node in free-list)
 * - data: used only when block is ALLOCATED (user payload)
 */
typedef union Block {
    union Block *next;
    uint8_t data[BLOCK_SIZE];
} Block;


/*
 * memory_pool: actual storage area split into fixed-size blocks
 * free_list  : head pointer to linked list of available blocks
 */
static Block memory_pool[TOTAL_BLOCKS];
static Block *free_list = NULL;

/*
 * Checks whether ptr belongs to this pool and points exactly
 * to the start of one block.
 */
static int is_ptr_from_pool(const void *ptr) {
    const Block *start = &memory_pool[0];
    const Block *end = &memory_pool[TOTAL_BLOCKS];
    const Block *block_ptr = (const Block *)ptr;

    if (ptr == NULL) {
        return 0;
    }
    if (block_ptr < start || block_ptr >= end) {
        return 0;
    }

    return (((uintptr_t)block_ptr - (uintptr_t)start) % sizeof(Block)) == 0;
}

/*
 * Initializes free-list as:
 * block0 -> block1 -> ... -> blockN -> NULL
 */
void init_allocator(void) {
    free_list = &memory_pool[0];

    for (size_t i = 0; i < TOTAL_BLOCKS - 1; i++) {
        memory_pool[i].next = &memory_pool[i + 1];
    }
    memory_pool[TOTAL_BLOCKS - 1].next = NULL;
}

/*
 * Allocates one block from the head of free-list.
 * Returns pointer to payload area (data) or NULL if pool is full.
 */
void *pool_allocator(void) {
    if (free_list == NULL) {
        printf("All blocks are already in use\n");
        return NULL;
    }

    Block *allocated = free_list;
    free_list = free_list->next;
    return (void *)allocated->data;
}

/*
 * Frees one block back to pool.
 * Simple O(1) push at head of free-list.
 */
int pool_free(void *ptr) {
    if (!is_ptr_from_pool(ptr)) {
        printf("Error: pointer does not belong to this pool\n");
        return -1;
    }

    Block *block = (Block *)ptr;
    block->next = free_list;
    free_list = block;
    return 0;
}

/*
 * Debug helper: prints current free-list chain.
 */
void display_free_blocks(void) {
    if (free_list == NULL) {
        printf("Free list is empty (pool fully occupied)\n");
        return;
    }

    printf("Free list: ");
    for (Block *p = free_list; p != NULL; p = p->next) {
        printf("%p -> ", (void *)p);
    }
    printf("NULL\n");
}

/*
 * Writes user data into an allocated block.
 * Validates pointers and size before memcpy.
 */
int pool_write(void *ptr, const void *data, size_t size) {
    if (ptr == NULL || data == NULL) {
        printf("Error: NULL pointer provided\n");
        return -1;
    }
    if (!is_ptr_from_pool(ptr)) {
        printf("Error: pointer does not belong to this pool\n");
        return -2;
    }
    if (size > BLOCK_SIZE) {
        printf("Error: write size %zu exceeds block size %zu\n", size, (size_t)BLOCK_SIZE);
        return -3;
    }

    memcpy(ptr, data, size);
    return 0;
}

int main(void) {
    /* Basic machine/pool information */
    printf("Machine pointer size : %zu bytes\n", POINTER_SIZE);
    printf("Pool size            : %zu bytes\n", (size_t)MEMORY_POOL_SIZE);
    printf("Block size           : %zu bytes\n", (size_t)BLOCK_SIZE);
    printf("Total blocks         : %zu\n\n", (size_t)TOTAL_BLOCKS);

    /* Step 1: initialize allocator */
    init_allocator();

    printf("=== Initial free list ===\n");
    display_free_blocks();
    printf("\n");

    /* Step 2: allocate all blocks and store integer data */
    void *blocks[TOTAL_BLOCKS];
    int value = 10;

    printf("=== Allocating all blocks ===\n");
    for (size_t i = 0; i < TOTAL_BLOCKS; i++) {
        blocks[i] = pool_allocator();
        if (blocks[i] == NULL) {
            printf("Allocation failed at block %zu\n", i);
            break;
        }

        value += 5;
        pool_write(blocks[i], &value, sizeof(value));
        printf("Block %3zu -> %p, data = %d\n", i, blocks[i], *((int *)blocks[i]));
    }
    printf("\n");

    /* Step 3: free-list should now be empty */
    printf("=== Free list after full allocation ===\n");
    display_free_blocks();
    printf("\n");

    /* Step 4: one extra allocation should fail */
    printf("=== Allocating one extra block (expected NULL) ===\n");
    (void)pool_allocator();
    printf("\n");

    /* Step 5: free a few blocks back to pool */
    printf("=== Freeing blocks 2, 5, 8 ===\n");
    pool_free(blocks[2]);
    pool_free(blocks[5]);
    pool_free(blocks[8]);
    display_free_blocks();
    printf("\n");

    /* Step 6: allocate again (should reuse recently freed blocks first) */
    printf("=== Re-allocating 3 blocks ===\n");
    void *r1 = pool_allocator();
    void *r2 = pool_allocator();
    void *r3 = pool_allocator();
    printf("Reallocated: %p, %p, %p\n", r1, r2, r3);

    return 0;
}