#include <stdio.h>
#include "buddy.h"

int main(void) {
    char *a = smalloc(200);

    if (a == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    printf("First allocation: %p\n", (void *)a);

    sfree(a);

    char *b = smalloc(200);

    printf("Second allocation: %p\n", (void *)b);

    return 0;
}