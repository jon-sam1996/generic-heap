#include <stdio.h>
#include "heap.h"


int int_cmp(void* a, void* b) {
    int x = *(int*)a;
    int y = *(int*)b;
    return x - y;
}

int main() {
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    if (!data) {
        fprintf(stderr, "initial alloc failed\n");
        return 1;
    }

    Heap* heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    if (!heap) {
        fprintf(stderr, "heap creation failed\n");
        return 1;
    }

    int values[] = {42, 13, 7, 99, 5, 88};
    for (int i = 0; i < 6; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(heap, val);
    }

    printf("Heap pop (sorted order):\n");
    while (!heap_is_empty(heap)) {
        int* val = (int*)heap_pop(heap);
        printf("%d ", *val);
        free(val);
    }
    printf("\n");

    heap_free(heap);
    return 0;
}