#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>

// struct to store the header info
typedef struct Block
{
    size_t size;
    struct Block *next;
} Block;

// total memroy pool size
#define MEMORY_POOL_SIZE 1024 //1024 bytes

static char memory_pool[MEMORY_POOL_SIZE];
Block *free_list = (Block *)memory_pool;
static uint32_t total_free_size;

void init_pool(){
    total_free_size = MEMORY_POOL_SIZE - sizeof(Block);
    free_list->next = NULL;
    free_list->size = total_free_size;
}

void *alloc_pool(size_t size){
    Block *current = free_list;
    Block *prev = NULL;
    
    // Traverse the free list to find a suitable block
    while(current != NULL){
        // Check if current block has enough space (including header for next block)
        if(current->size >= size){
            void *user_memory = (void *)(current + 1); // pointer after the header
            
            // If remaining space is large enough for another block
            if(current->size >= size + sizeof(Block)){
                // Split the block
                Block *new_free_block = (Block *)((char *)user_memory + size);
                new_free_block->size = current->size - size - sizeof(Block);
                new_free_block->next = NULL;
                
                // Update current block as allocated
                current->size = size;
                
                // Update free list
                if(prev == NULL){
                    free_list = new_free_block;
                }else{
                    prev->next = new_free_block;
                }
            }else{
                // Use entire block (not enough space to split)
                if(prev == NULL){
                    free_list = current->next;
                }else{
                    prev->next = current->next;
                }
            }
            
            total_free_size -= (size + sizeof(Block));
            return user_memory;
        }
        
        prev = current;
        current = current->next;
    }
    
    // No suitable block found
    return NULL;
}

void free_pool(void *ptr){
    if(ptr == NULL) return;
    
    // Get the block header (just before the user memory)
    Block *block_to_free = (Block *)ptr - 1;
    size_t freed_size = block_to_free->size + sizeof(Block);
    
    // Find the correct position in the free list (keep it sorted by address)
    Block *current = free_list;
    Block *prev = NULL;
    
    // Find where to insert this block (maintain address order)
    while(current != NULL && current < block_to_free){
        prev = current;
        current = current->next;
    }
    
    // Insert the block into the free list
    if(prev == NULL){
        // Insert at the beginning
        block_to_free->next = free_list;
        free_list = block_to_free;
    }else{
        // Insert in the middle or end
        block_to_free->next = current;
        prev->next = block_to_free;
    }
    
    // Coalesce with next block if adjacent
    if(block_to_free->next != NULL){
        Block *next_block = block_to_free->next;
        // Check if blocks are adjacent in memory
        if((char *)block_to_free + sizeof(Block) + block_to_free->size == (char *)next_block){
            block_to_free->size += sizeof(Block) + next_block->size;
            block_to_free->next = next_block->next;
        }
    }
    
    // Coalesce with previous block if adjacent
    if(prev != NULL){
        // Check if prev and current block are adjacent
        if((char *)prev + sizeof(Block) + prev->size == (char *)block_to_free){
            prev->size += sizeof(Block) + block_to_free->size;
            prev->next = block_to_free->next;
        }
    }
    
    total_free_size += freed_size;
}

int main(){
    // Initialize the pool
    init_pool();
    printf("Pool initialized. Free size: %u bytes\n\n", total_free_size);
    
    // Test allocations
    int *arr1 = (int *)alloc_pool(5 * sizeof(int));
    printf("Allocated arr1 (20 bytes): %p\n", arr1);
    printf("Free size: %u bytes\n\n", total_free_size);
    
    char *str1 = (char *)alloc_pool(10);
    printf("Allocated str1 (10 bytes): %p\n", str1);
    printf("Free size: %u bytes\n\n", total_free_size);
    
    int *arr2 = (int *)alloc_pool(3 * sizeof(int));
    printf("Allocated arr2 (12 bytes): %p\n", arr2);
    printf("Free size: %u bytes\n\n", total_free_size);
    
    // Free middle block
    printf("Freeing str1...\n");
    free_pool(str1);
    printf("Free size after freeing str1: %u bytes\n\n", total_free_size);
    
    // Free first block - should coalesce with str1
    printf("Freeing arr1...\n");
    free_pool(arr1);
    printf("Free size after freeing arr1: %u bytes\n\n", total_free_size);
    
    // Free last block - should coalesce everything
    printf("Freeing arr2...\n");
    free_pool(arr2);
    printf("Free size after freeing arr2: %u bytes\n\n", total_free_size);

    return 0;
}