#ifndef FREELIST_H
#define FREELIST_H
#include <stddef.h>


typedef struct common_header {
    int size;                     
    struct common_header *next;   
} common_header_t;

extern common_header_t *list_head;
void init_free_list(void *mem, size_t mem_size);
void freelist_stats(size_t *N, size_t *F, size_t *L);
#endif
