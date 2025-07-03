//
// Created by jonat on 03/07/2025.
//

#ifndef GENERIC_HEAP_HEAP_H
#define GENERIC_HEAP_HEAP_H


typedef struct Heap Heap;


Heap* heap_create(int (*cmp)(void*, void*));
void heap_destroy(Heap* heap);

void heap_insert(Heap* heap, void* item);
void* heap_extract(Heap* heap);
void* heap_peek(const Heap* heap);

int heap_size(const Heap* heap);
int heap_is_empty(const Heap* heap);


#endif //GENERIC_HEAP_HEAP_H
