# Generic Heap in C

A generic min-heap implementation in C using `void*` pointers and a user-defined comparison function.

## Features

- Works with any data type
- Dynamic resizing
- Core heap operations (push, pop, peek, etc.)
- You provide your own comparison function

## API Overview

### `Heap* build_min_heap(void** data, size_t size, size_t capacity, CompareFunc cmp);`

Creates a new min-heap using the given array of pointers.
- `data`: pointer array (can be empty initially)
- `size`: number of elements currently in the array
- `capacity`: total capacity of the array
- `cmp`: your comparison function (`int cmp(void*, void*)`)

### `void heap_push(Heap* heap, void* item);`

Inserts a new element into the heap.

### `void* heap_pop(Heap* heap);`

Removes and returns the smallest element from the heap.

### `void* heap_peek(const Heap* heap);`

Returns the smallest element **without removing** it.

### `size_t heap_size(const Heap* heap);`

Returns the number of elements currently in the heap.

### `bool heap_is_empty(const Heap* heap);`

Returns true if the heap is empty.

### `void heap_free(Heap* heap);`

Frees the heap structure and internal array.  
**Important:** you are responsible for freeing the data items stored in the heap.

## Example

```c

int int_cmp(void* a, void* b) {
    int x = *(int*)a;
    int y = *(int*)b;
    return x - y;
}
int main() {
    int* values[6];
    for (int i = 0; i < 6; ++i) {
        values[i] = malloc(sizeof(int));
    }
    *values[0] = 42; *values[1] = 5; *values[2] = 99;
    *values[3] = 7;  *values[4] = 13; *values[5] = 88;

    Heap* heap = build_min_heap((void**)values, 0, 6, int_cmp);

    for (int i = 0; i < 6; ++i) {
        heap_push(heap, values[i]);
    }

    printf("Heap pop (sorted order):\n");
    while (!heap_is_empty(heap)) {
        int* val = (int*)heap_pop(heap);
        printf("%d ", *val);
        free(val); // free the element manually
    }
    printf("\n");

    heap_free(heap); // free the heap structure
    return 0;
}

