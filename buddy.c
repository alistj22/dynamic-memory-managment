#include "buddy.h"

buddy_block_t *free_lists[MAX_ORDER + 1] = {NULL};

size_t block_size_for_order(int order) {
    if (order < 0 || order > MAX_ORDER) {
        return 0;
    }
    return (size_t)MIN_BLOCK_SIZE << order;
}