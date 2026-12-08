#ifndef BUDDY_H
#define BUDDY_H

#include <stddef.h>

#define MIN_BLOCK_SIZE 32
#define MAX_ORDER 18
#define NUM_ORDERS (MAX_ORDER + 1)

typedef struct buddy_block {
    struct buddy_block *next;
} buddy_block_t;

size_t block_size_for_order(int order);

typedef struct {
    size_t order;
    size_t requested_size;
} buddy_alloc_header_t;

void *smalloc(size_t num_bytes);

void sfree(void *p);

void allocator_stats(size_t *N, size_t *F, size_t *L);

#endif  
