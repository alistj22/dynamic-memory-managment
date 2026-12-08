#include <stdio.h>
#include "buddy.h"

void test_free_lists(void);


#include <string.h>


int main(void) {
    char *p = smalloc(200);

    if (p == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    memset(p, 'A', 200);

    printf("Allocation succeeded: %p\n", (void *)p);
    printf("First byte: %c\n", p[0]);
    printf("Last byte: %c\n", p[199]);

    return 0;
}