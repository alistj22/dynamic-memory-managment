#define _GNU_SOURCE
#include "buddy.h"
#include <sys/mman.h>
#include <stddef.h>
#include <stdio.h>

buddy_block_t *free_lists[MAX_ORDER + 1] = {NULL};

size_t block_size_for_order(int order) {
    if (order < 0 || order > MAX_ORDER) {
        return 0;
    }
    return (size_t)MIN_BLOCK_SIZE << order;
}

static void add_free_block(buddy_block_t *block, int order) {
    block->next = free_lists[order];
    free_lists[order] = block;
}

static buddy_block_t *remove_free_block(int order) {
    buddy_block_t *pointer = NULL;
    if (order<0 || order >MAX_ORDER){
        return NULL;
    }

    if (free_lists[order]==NULL){
        return NULL;
    }

    pointer = free_lists[order];
    free_lists[order] = free_lists[order]->next ;
    pointer->next = NULL;
    return pointer;

}

static int order_for_size(size_t bytes) {
    for (int order =0; order <=MAX_ORDER;order++){
        if (bytes <= block_size_for_order(order)){
            return order;
        }
    }
    return -1;
}

static char *pool_base = NULL;

static int buddy_init(void) {
    if (pool_base != NULL) {
        return 0;
    }
    static char *eightMiB = NULL;
    static char *twoMiB = NULL;
    void *h_ptr = mmap(
        NULL,                   
        10*1024*1024,               
        PROT_READ | PROT_WRITE, 
        MAP_PRIVATE | MAP_ANONYMOUS, 
        -1,                     
        0                       
    );

    if (h_ptr == MAP_FAILED) {
        return -1;            
    }
    pool_base = h_ptr;  
    eightMiB = h_ptr;
    twoMiB = pool_base + 8*1024*1024;
    add_free_block((buddy_block_t *)eightMiB, 18);
    add_free_block((buddy_block_t *)twoMiB, 16);  
    return 0;        
}

static buddy_block_t *split_block(int order) {
    if (order <= 0 || order > MAX_ORDER) {
        return NULL;
    }
    buddy_block_t *block = remove_free_block(order);
    
    if (block == NULL) {
        return NULL;
    }
    size_t half_size = block_size_for_order(order - 1);

    buddy_block_t *second_half = (buddy_block_t *)((char *)block + half_size);
    add_free_block(second_half, order - 1);

    return block;

}


void test_free_lists(void) {
    buddy_init();
    buddy_block_t block_a = {NULL};
    buddy_block_t block_b = {NULL};

    add_free_block(&block_a, 3);
    add_free_block(&block_b, 3);

    printf("First block: %p\n", (void *)free_lists[3]);

    buddy_block_t *removed = remove_free_block(3);

    printf("Removed block: %p\n", (void *)removed);
    printf("New head: %p\n", (void *)free_lists[3]);
    printf("8 MiB block: %p\n", (void *)free_lists[18]);
    printf("2 MiB block: %p\n", (void *)free_lists[16]);
    printf("4 MiB list:  %p\n", (void *)free_lists[17]);

    buddy_block_t *first_half = split_block(18);

    printf("\nAfter splitting 8 MiB:\n");
    printf("Returned 4 MiB block: %p\n", (void *)first_half);
    printf("Free 4 MiB block:     %p\n", (void *)free_lists[17]);
    printf("8 MiB list:          %p\n", (void *)free_lists[18]);
}

