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

#endif  