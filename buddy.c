#include "buddy.h"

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
    if (order<0 && order >MAX_ORDER){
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