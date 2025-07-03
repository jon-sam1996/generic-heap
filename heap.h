//
// Created by jonat on 03/07/2025.
//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#ifndef GENERIC_HEAP_HEAP_H
#define GENERIC_HEAP_HEAP_H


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
