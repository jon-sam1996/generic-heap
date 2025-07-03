// A generic min-heap implementation in C using function pointers for comparisons.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A function pointer type for comparison function.
// Should return < 0 if first < second, 0 if equal, > 0 if first > second.
typedef int (*CompareFunc)(void *, void *);

// Internal swap helper for two pointers in the heap array.
void swap_ptr(void **data, size_t i, size_t smallest);

// Generic heap structure holding void* data.
struct Heap {
    void **data;             // Array of element pointers
    size_t heap_size;        // Number of elements currently in the heap
    size_t capacity;         // Allocated size of the data array
    CompareFunc cmp;         // User-provided comparison function
};

// Maintain the min-heap property from index downward.
void min_heapify(struct Heap *heap, size_t index);

// Create a min-heap from an existing array of void*.
struct Heap *build_min_heap(void **data, size_t size, size_t capacity, int (*cmp)(void *, void *)) {
    struct Heap *heap = malloc(sizeof(struct Heap));
    if (heap != NULL) {
        heap->data = data;
        heap->heap_size = size;
        heap->capacity = capacity;
        heap->cmp = cmp;

        // Start heapifying from the last parent to the root
        for (size_t i = size / 2; i > 0; --i) {
            min_heapify(heap, i - 1);
        }
    } else {
        fprintf(stderr, "initial Heap alloc failed.\n");
    }
    return heap;
}

// Ensures min-heap property by pushing down the element at index.
void min_heapify(struct Heap *heap, size_t index) {
    size_t i = index;
    while (i < heap->heap_size / 2) {
        size_t left_child = 2 * i + 1;
        size_t right_child = 2 * i + 2;
        size_t smallest = i;

        if ((left_child < heap->heap_size) &&
            (heap->cmp(heap->data[left_child], heap->data[smallest]) < 0)) {
            smallest = left_child;
        }
        if ((right_child < heap->heap_size) &&
            (heap->cmp(heap->data[right_child], heap->data[smallest]) < 0)) {
            smallest = right_child;
        }

        if (smallest != i) {
            swap_ptr(heap->data, i, smallest);
            i = smallest;
        } else {
            break;
        }
    }
}

// Insert an item into the heap, resizing if needed.
void heap_push(struct Heap *heap, void *item) {
    if (heap->capacity == heap->heap_size) {
        void **new_data = realloc(heap->data, (heap->heap_size * 2 + 1) * sizeof(void *));
        if (!new_data) {
            fprintf(stderr, "Heap realloc failed.\n");
            return;
        }
        heap->data = new_data;
        heap->capacity = heap->heap_size * 2 + 1;
    }

    size_t i = heap->heap_size;
    heap->data[i] = item;
    ++heap->heap_size;

    // Bubble-up to maintain heap property
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (heap->cmp(heap->data[i], heap->data[parent]) < 0) {
            swap_ptr(heap->data, i, parent);
            i = parent;
        } else {
            break;
        }
    }
}

// Remove and return the smallest item from the heap.
void *heap_pop(struct Heap *heap) {
    if (heap->heap_size == 0) {
        fprintf(stderr, "can't pop from empty heap\n");
        return NULL;
    }

    void *res = heap->data[0];
    heap->data[0] = heap->data[heap->heap_size - 1];
    heap->data[heap->heap_size - 1] = NULL;
    --heap->heap_size;
    min_heapify(heap, 0);
    return res;
}

// Return the smallest item without removing it.
void *heap_peek(const struct Heap *heap) {
    if (heap->heap_size == 0) {
        fprintf(stderr, "heap is empty, there's no peek\n");
        return NULL;
    }
    return heap->data[0];
}

// return the heap size
size_t heap_size(const struct Heap *heap) {
    return heap->heap_size;
}

// return true if heap is empty false otherwise
bool heap_is_empty(const struct Heap *heap) {
    if (heap->heap_size == 0) {
        return true;
    }
    return false;
}


// Free the heap structure (but not the items themselves!).
void heap_free(struct Heap *heap) {
    if (heap) {
        free(heap->data);  // Only the pointer array is freed
        free(heap);        // Free the heap structure
    }
}

// Swap helper function
void swap_ptr(void **data, size_t i, size_t smallest) {
    void *temp = data[smallest];
    data[smallest] = data[i];
    data[i] = temp;
}