#include "freelist.h"
common_header_t *tiny_head = NULL;
common_header_t *small_head = NULL;
common_header_t *medium_head = NULL;

void init_free_list(common_header_t **head, void *mem, size_t mem_size) {
    *head = (common_header_t *)mem;
    (*head)->size = (int)(mem_size - sizeof(common_header_t));
    (*head)->next = NULL;
}

void freelist_stats(common_header_t *head,size_t *N, size_t *F, size_t *L){      
    *N = 0;
    *F = 0;
    *L = 0;
    common_header_t *current = head;
    while(current!=NULL){
        *N +=1;
        *F+= current->size;
        if ((size_t)current->size > *L){
            *L = (size_t)current->size;
            
        }
        current=current->next;
    }
}