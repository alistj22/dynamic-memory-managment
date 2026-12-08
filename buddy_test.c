
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "buddy.h"

int main(void) {
    int failures = 0;

    printf("=== TEST 1: Recursive merging ===\n");

    void *a = smalloc(200);
    void *b = smalloc(200);
    void *c = smalloc(200);
    void *d = smalloc(200);

    if (!a || !b || !c || !d) {
        printf("FAIL: Could not allocate four blocks\n");
        return 1;
    }

    printf("A: %p\nB: %p\nC: %p\nD: %p\n", a, b, c, d);

    sfree(a);
    sfree(b);
    sfree(c);
    sfree(d);

    // 800 + 16 requires a 1024-byte buddy block.
    void *merged = smalloc(800);

    printf("Merged allocation: %p\n", merged);

    if (merged == a) {
        printf("PASS: Recursive merging appears to work\n");
    } else {
        printf("FAIL: Expected reuse of the original region\n");
        failures++;
    }

    sfree(merged);

    printf("\n=== TEST 2: Memory exhaustion ===\n");

    // Hold onto every allocation so memory cannot be reused.
    enum { MAX_POINTERS = 20000 };
    void **pointers = calloc(MAX_POINTERS, sizeof(void *));

    if (pointers == NULL) {
        printf("FAIL: Could not create test pointer array\n");
        return 1;
    }

    int count = 0;

    while (count < MAX_POINTERS) {
        void *p = smalloc(1024);

        if (p == NULL) {
            break;
        }

        memset(p, 'X', 1024);
        pointers[count++] = p;
    }

    printf("Successful allocations: %d\n", count);

    if (count > 0 && count < MAX_POINTERS) {
        printf("PASS: Allocator returned NULL when full\n");
    } else {
        printf("FAIL: Exhaustion was not demonstrated\n");
        failures++;
    }

    // Return all memory to the buddy allocator.
    for (int i = 0; i < count; i++) {
        sfree(pointers[i]);
    }

    free(pointers);

    printf("\n=== TEST 3: Edge cases ===\n");

    // Freeing NULL must do nothing.
    sfree(NULL);
    printf("PASS: sfree(NULL) did not crash\n");

    // Maximum supported buddy block is 8 MiB.
    void *too_big = smalloc(9 * 1024 * 1024);

    if (too_big == NULL) {
        printf("PASS: Oversized request rejected\n");
    } else {
        printf("FAIL: Oversized request accepted\n");
        failures++;
        sfree(too_big);
    }

    // Tests protection against size_t overflow.
    void *overflow = smalloc(SIZE_MAX);

    if (overflow == NULL) {
        printf("PASS: SIZE_MAX request rejected\n");
    } else {
        printf("FAIL: SIZE_MAX request accepted\n");
        failures++;
        sfree(overflow);
    }

    // Different allocations should not overwrite each other.
    char *x = smalloc(100);
    char *y = smalloc(100);

    if (x == NULL || y == NULL) {
        printf("FAIL: Could not allocate test blocks\n");
        failures++;
    } else {
        memset(x, 'A', 100);
        memset(y, 'B', 100);

        int valid = 1;

        for (int i = 0; i < 100; i++) {
            if (x[i] != 'A' || y[i] != 'B') {
                valid = 0;
                break;
            }
        }

        if (valid) {
            printf("PASS: Allocated blocks are independent\n");
        } else {
            printf("FAIL: Allocations interfere with each other\n");
            failures++;
        }
    }

    sfree(x);
    sfree(y);

    printf("\n=== FINAL RESULT ===\n");
    printf("%d test group failure(s)\n", failures);

    return failures == 0 ? 0 : 1;
}
