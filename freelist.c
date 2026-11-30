#include "freelist.h"
common_header_t *list_head = NULL;

void init_free_list(void *mem, size_t mem_size) {
    // Initialize the freelist (list_head is assumed to be defined in this scope)
    list_head = (common_header_t *)mem;
    list_head->size = (int)(mem_size - sizeof(common_header_t));
    list_head->next = NULL;
}

void freelist_stats(size_t* N, size_t* F, size_t* L){            //README OF C_Allocation_stress_test.c defined function wiht parameters size but size doesn't exist in C? ask
    *N = 0;
    *F = 0;
    *L = 0;
    common_header_t *current = list_head;
    while(current!=NULL){
        *N +=1;
        *F+= current->size;
        if ((size_t)current->size > *L){
            *L = current->size;
            
        }
        current=current->next;
    }
}