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


static void *best_fit_smalloc(size_t num_bytes, common_header_t **head){
    common_header_t *current = *head;                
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
            *head = new_header;
        } else {
            smallest_previous->next = new_header;
        }
        
    }
    else{
        if (smallest_previous == NULL) {
            *head = smallest->next;
        } else {
            smallest_previous->next = smallest->next;
        }
        smallest->next = NULL;
        
    }
    
    return (char *)smallest + sizeof(common_header_t); 
    
}

bool tiny_allocated = false;
bool small_allocated = false;
bool medium_allocated = false;

void *tiny_mem = NULL;
void *small_mem = NULL;
void *medium_mem = NULL;

void *smalloc(size_t num_bytes){     
    if (num_bytes > SIZE_MAX - 7) {
        return NULL;
    }

    size_t aligned_size = ((num_bytes + 7) / 8) * 8;
    if (aligned_size > SIZE_MAX - sizeof(common_header_t)) {
        return NULL;
    }

    if(aligned_size+sizeof(common_header_t)<=256){
        if (tiny_allocated == false){
            tiny_mem = get_mem_block(NULL, 1024*1024);
            if (tiny_mem != NULL) {
                tiny_allocated = true;
                init_free_list(&tiny_head, tiny_mem, 1024 * 1024);
            }
            
           
        }
        void *result = best_fit_smalloc(aligned_size, &tiny_head);  
        if (result != NULL) {
            return result;
        }

    }
    if(aligned_size+sizeof(common_header_t) <=8*1024){
        if (small_allocated == false){
            small_mem = get_mem_block(NULL, 3*1024*1024);
            if (small_mem != NULL) {
                small_allocated = true;
                init_free_list(&small_head, small_mem, 3*1024 * 1024);
            }
            
        }
        void *result = best_fit_smalloc(aligned_size, &small_head);  
        if (result != NULL) {
            return result;
        }
    }
    if(aligned_size+sizeof(common_header_t)<=32*1024){
        if (medium_allocated == false){
            medium_mem = get_mem_block(NULL, 6*1024*1024);
            if (medium_mem != NULL) {
                medium_allocated = true;
                init_free_list(&medium_head, medium_mem, 6*1024 * 1024);
            }
            
        }
        void *result = best_fit_smalloc(aligned_size, &medium_head);  
        if (result != NULL) {
            return result;
        }
    }
    return NULL;
    
}   


void merge(common_header_t *head) {
    common_header_t *current = head;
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
    common_header_t **head = NULL;

    uintptr_t address = (uintptr_t)mem_ptr;

    if (tiny_mem != NULL &&address >= (uintptr_t)tiny_mem && address - (uintptr_t)tiny_mem < 1024 * 1024) {
        head = &tiny_head;
    }
    else if (small_mem != NULL && address >= (uintptr_t)small_mem &&address - (uintptr_t)small_mem < 3 * 1024 * 1024) {
        head = &small_head;
    }
    else if (medium_mem != NULL &&address >= (uintptr_t)medium_mem &&address - (uintptr_t)medium_mem < 6 * 1024 * 1024) {
        head = &medium_head;
    }
    else {
        return;
    }
    common_header_t *header =
        (common_header_t *)((char *)mem_ptr - sizeof(common_header_t));

    common_header_t *current = *head;

    if (*head == NULL) {
        header->next = NULL;
        *head = header;
        merge(*head);
        return;
    }

    if ((uintptr_t)header < (uintptr_t)(*head)) {
        header->next = *head;
        *head = header;
        merge(*head);
        return;
    }
    while (current != NULL) {
        if (current->next == NULL || (uintptr_t)current->next > (uintptr_t)header) {
            header->next = current->next;
            current->next = header;
            merge(*head);
            return;
        }

        current = current->next;
    }
}

static void print_free_list(common_header_t *head) {
    common_header_t *current = head;
    while (current != NULL) {
        printf("[%d]", current->size);
        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }
    printf("\n");
}

void allocator_list_dump(void) {
    printf("Tiny: ");
    print_free_list(tiny_head);

    printf("Small: ");
    print_free_list(small_head);

    printf("Medium: ");
    print_free_list(medium_head);
}

size_t allocator_req_mem(size_t num_bytes){
    return num_bytes+sizeof(common_header_t);
}

void allocator_stats(size_t *N, size_t *F, size_t *L) {
    size_t tiny_N, tiny_F, tiny_L;
    size_t small_N, small_F, small_L;
    size_t medium_N, medium_F, medium_L;

    freelist_stats(tiny_head, &tiny_N, &tiny_F, &tiny_L);
    freelist_stats(small_head, &small_N, &small_F, &small_L);
    freelist_stats(medium_head, &medium_N, &medium_F, &medium_L);

    *N = tiny_N + small_N + medium_N;
    *F = tiny_F + small_F + medium_F;
    *L = tiny_L;

    if (small_L > *L) {
        *L = small_L;
    }

    if (medium_L > *L) {
        *L = medium_L;
    }
}

void allocator_fragmentation(void) {
    size_t tiny_N, tiny_F, tiny_L;
    size_t small_N, small_F, small_L;
    size_t medium_N, medium_F, medium_L;

    freelist_stats(tiny_head, &tiny_N, &tiny_F, &tiny_L);

    double tiny_frag;

    if (tiny_F == 0) {
        tiny_frag = 0.0;
    }
    else {
        tiny_frag = 1.0 - (double)tiny_L / tiny_F;
    }

    freelist_stats(small_head, &small_N, &small_F, &small_L);

    double small_frag;

    if (small_F == 0) {
        small_frag = 0.0;
    }
    else {
        small_frag = 1.0 - (double)small_L / small_F;
    }

    freelist_stats(medium_head, &medium_N, &medium_F, &medium_L);

    double medium_frag;

    if (medium_F == 0) {
        medium_frag = 0.0;
    }
    else {
        medium_frag = 1.0 - (double)medium_L / medium_F;
    }

    printf("TINY fragmentation: %.4f\n", tiny_frag);
    printf("SMALL fragmentation: %.4f\n", small_frag);
    printf("MEDIUM fragmentation: %.4f\n", medium_frag);
}

size_t allocator_free_mem_size(void) {
    size_t N, F, L;
    allocator_stats(&N, &F, &L);
    return F;
}