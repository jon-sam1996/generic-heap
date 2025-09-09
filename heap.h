//
// Created by jonat on 03/07/2025.
//

#ifndef GENERIC_HEAP_HEAP_H
#define GENERIC_HEAP_HEAP_H

#include <stddef.h>
#include <stdbool.h>

// A function pointer type for comparison function.
// Should return < 0 if first < second, 0 if equal, > 0 if first > second.
typedef int (*CompareFunc)(void *, void *);

// Generic heap structure holding void* data.
struct Heap {
    void **data;             // Array of element pointers
    size_t heap_size;        // Number of elements currently in the heap
    size_t capacity;         // Allocated size of the data array
    CompareFunc cmp;         // User-provided comparison function
};
typedef struct Heap Heap;



Heap* build_min_heap(void**data,size_t size,size_t capacity ,int (*cmp)(void*, void*));

void heap_destroy(Heap* heap);

void heap_push(struct Heap* heap, void* item);
void* heap_pop(struct Heap* heap);
void* heap_peek(const Heap* heap);
void heap_free(struct Heap* heap);

size_t heap_size(const Heap* heap);
bool heap_is_empty(const Heap* heap);


#endif //GENERIC_HEAP_HEAP_H
