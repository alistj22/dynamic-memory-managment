#include "allocator.h"
#include "freelist.h"
#include <sys/mman.h>
#include <stdbool.h>
#include <stdio.h>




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
    while (current != NULL){             
        if (current->size >= 0 && (size_t)current->size >= num_bytes + sizeof(common_header_t)) {                                             
            common_header_t *new_header = (common_header_t *)((char *)current + sizeof(common_header_t) + num_bytes);
            new_header->size = current->size -num_bytes-sizeof(common_header_t);
            new_header->next = current->next;
            if (previous == NULL) {
                list_head = new_header;
            } else {
                previous->next = new_header;
            }
            current->size = num_bytes;
            current->next = NULL;
            
            return ((char *)current +sizeof(common_header_t));
        }
        else if (current->size >= 0 && (size_t)current->size >= num_bytes) {
            if (previous == NULL) {
                list_head = current->next;
            } else {
                previous->next = current->next;
            }
            current->next = NULL;
            return ((char *)current +sizeof(common_header_t));
        }
        else{
            previous = current;
            current = current->next;
            
        }
    } 
    return NULL;
}


void sfree(void *mem_ptr) {
    if (mem_ptr == NULL) {
        return;
    }
    common_header_t *header =(common_header_t *)((char *)mem_ptr - sizeof(common_header_t));
    header->next = list_head;
    list_head = header;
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