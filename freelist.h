#ifndef FREELIST_H
#define FREELIST_H


typedef struct common_header {
    int size;                     
    struct common_header *next;   
} common_header_t;

extern common_header_t *list_head;

#endif
