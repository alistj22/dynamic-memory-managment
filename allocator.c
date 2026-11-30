#include "allocator.h"
#include "freelist.h"
#include <sys/mman.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>




void *get_mem_block(void *addr, size_t mem_size) {
    void *h_ptr = mmap(
        addr,                   // starting address hint (NULL lets kernel choose)
        mem_size,               // number of bytes requested
        PROT_READ | PROT_WRITE, // memory should be readable and writable
        MAP_PRIVATE | MAP_ANONYMOUS, // private mapping, not backed by a file
        -1,                     // no file descriptor needed
        0                       // offset must be zero for MAP_ANONYMOUS
    );

    if (h_ptr == MAP_FAILED) {
        return NULL;            // return NULL if mmap fails
    }
    return h_ptr;               // otherwise return the allocated memory
}

bool mem_allocated = false;

void *smalloc(size_t num_bytes){
    char *mem= NULL;
    
    if (list_head == NULL && mem_allocated ==false){
        mem = get_mem_block(NULL, MEM_SIZE);
        if (mem ==NULL){
            return NULL;
        }
        else{
            mem_allocated = true;
        }
    
    init_free_list(mem, MEM_SIZE);
    }
    common_header_t *current = list_head;                //declararing a new pointer variable  of struct type common header that points to list_head
    common_header_t *previous = NULL;
    common_header_t *smallest =NULL;
    common_header_t *smallest_previous = NULL;
    while (current != NULL){             
        if (current->size >= 0 && (size_t)current->size >= num_bytes && smallest !=NULL) {        
            if(smallest->size >current->size){
               smallest = current;
               smallest_previous = previous;
            }
        }
        else if (current->size >= 0 && (size_t)current->size >= num_bytes && smallest ==NULL){
            smallest = current;
            smallest_previous = previous;
        }
        previous = current;
        current = current->next;
        
    
    }
    
    if (smallest == NULL) {
        return NULL;
    }
    if ((size_t)smallest->size > num_bytes + sizeof(common_header_t)){
        common_header_t *new_header = (common_header_t *)((char *)smallest + sizeof(common_header_t) + num_bytes);
        new_header->size =smallest->size- sizeof(common_header_t) - num_bytes;
        new_header->next = smallest->next;
        smallest->next = NULL;
        smallest->size = num_bytes;
        if (smallest_previous == NULL) {
            list_head = new_header;
        } else {
            smallest_previous->next = new_header;
        }
        
    }
    else{
        if (smallest_previous == NULL) {
            list_head = smallest->next;
        } else {
            smallest_previous->next = smallest->next;
        }
        smallest->next = NULL;
        
    }
    
    return (char *)smallest + sizeof(common_header_t); 
    
}

void merge(void){
    common_header_t *current = list_head;
    while(current!=NULL&&current->next!=NULL){
        if ((char *)current + sizeof(common_header_t) + current->size== (char *)current->next) {
            current->size = current->size + sizeof(common_header_t) +current->next->size;
            current->next = current->next->next;
            
        }
        else{
            current = current->next;
        }
    }
}

void sfree(void *mem_ptr) {
    if (mem_ptr == NULL) {
        return;
    }
    common_header_t *current = list_head;                
    common_header_t *header =(common_header_t *)((char *)mem_ptr - sizeof(common_header_t));
    if(list_head==NULL){
        header->next = NULL;
        list_head=header;
        merge();
        return;
    }
    if ((uintptr_t)list_head > (uintptr_t)header){                       //uintptr turn pointers into integers to be able to compare them in C
            header->next = list_head;
            list_head = header;
            merge();
            return;
        }
    while (current !=NULL){
        if (current->next == NULL ||(uintptr_t)current->next > (uintptr_t)header){
            header->next = current->next;
            current->next = header;
            merge();
            return;
        }
        else{
            current=current->next;
            
        }

    }
    
}

void allocator_list_dump(void){
    common_header_t *current = list_head;
    while(current!= NULL){
        printf("[%d]", current->size);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("\n");
}

size_t allocator_free_mem_size(void){
    common_header_t *current = list_head;
    size_t free_mem_size = 0;
    while(current!= NULL){
        free_mem_size += current->size;
        current = current->next;
    }
    return free_mem_size;
}

size_t allocator_req_mem(size_t num_bytes){
    return num_bytes+sizeof(common_header_t);
}

void allocator_stats(size_t* N, size_t* F, size_t* L){            //README OF C_Allocation_stress_test.c defined function wiht parameters size but size doesn't exist in C? ask
   freelist_stats(N, F, L);                                       //readme require use of freelist function to compute this, how is it useful
}