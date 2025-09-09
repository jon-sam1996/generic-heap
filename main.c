/**
 * Generic Heap Test Suite
 * 
 * This file contains comprehensive tests for the generic heap implementation.
 * Tests cover basic operations, edge cases, and error conditions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include "heap.h"

// Test result tracking
static int tests_passed = 0;
static int tests_failed = 0;
static int current_test_number = 0;
static int subtest_counter = 0;

// Comparison functions for different data types
int int_cmp(void* a, void* b) {
    int x = *(int*)a;
    int y = *(int*)b;
    return x - y;
}

int string_cmp(void* a, void* b) {
    char* str_a = *(char**)a;
    char* str_b = *(char**)b;
    return strcmp(str_a, str_b);
}

// Comparison function for floating point numbers
int float_cmp(void* a, void* b) {
    float x = *(float*)a;
    float y = *(float*)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

// Comparison function for custom struct (Person with age)
typedef struct {
    char name[20];
    int age;
} Person;

int person_age_cmp(void* a, void* b) {
    Person* p1 = (Person*)a;
    Person* p2 = (Person*)b;
    return p1->age - p2->age;
}

// Comparison function for integers in descending order (max-heap behavior)
int int_desc_cmp(void* a, void* b) {
    int x = *(int*)a;
    int y = *(int*)b;
    return y - x;  // Reverse order for max-heap
}

// Test helper macros
#define ASSERT_EQ(expected, actual, message) \
    do { \
        subtest_counter++; \
        if ((expected) == (actual)) { \
            printf("✓ Sub-test %d.%d: %s\n", current_test_number, subtest_counter, message); \
            tests_passed++; \
        } else { \
            printf("✗ Sub-test %d.%d: %s - Expected: %d, Got: %d\n", current_test_number, subtest_counter, message, (int)(expected), (int)(actual)); \
            tests_failed++; \
        } \
    } while(0)

#define ASSERT_TRUE(condition, message) \
    do { \
        subtest_counter++; \
        if (condition) { \
            printf("✓ Sub-test %d.%d: %s\n", current_test_number, subtest_counter, message); \
            tests_passed++; \
        } else { \
            printf("✗ Sub-test %d.%d: %s\n", current_test_number, subtest_counter, message); \
            tests_failed++; \
        } \
    } while(0)

#define ASSERT_FALSE(condition, message) \
    do { \
        subtest_counter++; \
        if (!(condition)) { \
            printf("✓ Sub-test %d.%d: %s\n", current_test_number, subtest_counter, message); \
            tests_passed++; \
        } else { \
            printf("✗ Sub-test %d.%d: %s\n", current_test_number, subtest_counter, message); \
            tests_failed++; \
        } \
    } while(0)

// Test functions
void test_basic_heap_operations() {
    printf("\n=== Test 1: Basic Heap Operations ===\n");
    printf("Running test #1...\n");
    current_test_number = 1;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    
    ASSERT_TRUE(heap != NULL, "Heap creation should succeed");
    ASSERT_TRUE(heap_is_empty(heap), "New heap should be empty");
    ASSERT_EQ(0, heap_size(heap), "New heap should have size 0");
    
    // Test push operations
    int values[] = {42, 13, 7, 99, 5, 88};
    for (int i = 0; i < 6; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(heap, val);
    }

    ASSERT_FALSE(heap_is_empty(heap), "Heap should not be empty after pushes");
    ASSERT_EQ(6, heap_size(heap), "Heap should have size 6 after 6 pushes");
    
    // Test peek operation
    int* min_val = (int*)heap_peek(heap);
    ASSERT_TRUE(min_val != NULL, "Peek should return non-NULL for non-empty heap");
    ASSERT_EQ(5, *min_val, "Minimum value should be 5");
    
    // Test pop operations (should return values in sorted order)
    int expected_order[] = {5, 7, 13, 42, 88, 99};
    for (int i = 0; i < 6; i++) {
        int* val = (int*)heap_pop(heap);
        ASSERT_TRUE(val != NULL, "Pop should return non-NULL");
        ASSERT_EQ(expected_order[i], *val, "Pop should return values in sorted order");
        free(val);
    }
    
    ASSERT_TRUE(heap_is_empty(heap), "Heap should be empty after all pops");
    ASSERT_EQ(0, heap_size(heap), "Heap should have size 0 after all pops");
    
    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #1 completed successfully!\n");
}

void test_empty_heap_operations() {
    printf("\n=== Test 2: Empty Heap Operations ===\n");
    printf("Running test #2...\n");
    current_test_number = 2;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    
    // Test operations on empty heap
    void* peek_result = heap_peek(heap);
    ASSERT_TRUE(peek_result == NULL, "Peek on empty heap should return NULL");
    
    void* pop_result = heap_pop(heap);
    ASSERT_TRUE(pop_result == NULL, "Pop on empty heap should return NULL");
    
    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #2 completed successfully!\n");
}

void test_single_element_heap() {
    printf("\n=== Test 3: Single Element Heap ===\n");
    printf("Running test #3...\n");
    current_test_number = 3;
    subtest_counter = 0;
    
    size_t initial_capacity = 1;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    
    // Push single element
    int* val = malloc(sizeof(int));
    *val = 42;
    heap_push(heap, val);
    
    ASSERT_FALSE(heap_is_empty(heap), "Single element heap should not be empty");
    ASSERT_EQ(1, heap_size(heap), "Single element heap should have size 1");
    
    // Test peek
    int* peeked = (int*)heap_peek(heap);
    ASSERT_EQ(42, *peeked, "Peek should return the single element");
    
    // Test pop
    int* popped = (int*)heap_pop(heap);
    ASSERT_EQ(42, *popped, "Pop should return the single element");
    ASSERT_TRUE(heap_is_empty(heap), "Heap should be empty after popping single element");
    
    free(val);
    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #3 completed successfully!\n");
}

void test_heap_resizing() {
    printf("\n=== Test 4: Heap Resizing ===\n");
    printf("Running test #4...\n");
    current_test_number = 4;
    subtest_counter = 0;
    
    size_t initial_capacity = 2;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    
    // Push more elements than initial capacity to trigger resizing
    int values[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    for (int i = 0; i < 10; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(heap, val);
    }
    
    ASSERT_EQ(10, heap_size(heap), "Heap should have size 10 after pushing 10 elements");
    
    // Verify heap property is maintained after resizing
    int* min_val = (int*)heap_peek(heap);
    ASSERT_EQ(10, *min_val, "Minimum value should be 10");
    
    // Clean up
    while (!heap_is_empty(heap)) {
        int* val = (int*)heap_pop(heap);
        free(val);
    }

    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #4 completed successfully!\n");
}

void test_string_heap() {
    printf("\n=== Test 5: String Heap (Different Data Type) ===\n");
    printf("Running test #5...\n");
    current_test_number = 5;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, string_cmp);
    
    char* strings[] = {"zebra", "apple", "banana", "cherry"};
    for (int i = 0; i < 4; i++) {
        char** str_ptr = malloc(sizeof(char*));
        *str_ptr = strings[i];
        heap_push(heap, str_ptr);
    }
    
    ASSERT_EQ(4, heap_size(heap), "String heap should have size 4");
    
    // Test alphabetical ordering
    char* expected_order[] = {"apple", "banana", "cherry", "zebra"};
    for (int i = 0; i < 4; i++) {
        char** str_ptr = (char**)heap_pop(heap);
        ASSERT_TRUE(str_ptr != NULL, "String pop should return non-NULL");
        ASSERT_TRUE(strcmp(expected_order[i], *str_ptr) == 0, "Strings should be in alphabetical order");
        free(str_ptr);
    }
    
    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #5 completed successfully!\n");
}

void test_heap_property_maintenance() {
    printf("\n=== Test 6: Heap Property Maintenance ===\n");
    printf("Running test #6...\n");
    current_test_number = 6;
    subtest_counter = 0;
    
    size_t initial_capacity = 8;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    
    // Insert elements in random order
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10};
    for (int i = 0; i < 8; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(heap, val);
    }
    
    // Verify heap property: parent should be <= children
    for (size_t i = 0; i < heap->heap_size / 2; i++) {
        size_t left_child = 2 * i + 1;
        size_t right_child = 2 * i + 2;
        
        int parent_val = *(int*)heap->data[i];
        
        if (left_child < heap->heap_size) {
            int left_val = *(int*)heap->data[left_child];
            ASSERT_TRUE(parent_val <= left_val, "Parent should be <= left child");
        }
        
        if (right_child < heap->heap_size) {
            int right_val = *(int*)heap->data[right_child];
            ASSERT_TRUE(parent_val <= right_val, "Parent should be <= right child");
        }
    }
    
    // Clean up
    while (!heap_is_empty(heap)) {
        int* val = (int*)heap_pop(heap);
        free(val);
    }
    
    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #6 completed successfully!\n");
}

void test_edge_cases() {
    printf("\n=== Test 7: Edge Cases ===\n");
    printf("Running test #7...\n");
    current_test_number = 7;
    subtest_counter = 0;
    
    // Test with zero capacity
    void** data = malloc(0 * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, 0, int_cmp);
    
    ASSERT_TRUE(heap != NULL, "Heap creation with zero capacity should succeed");
    
    // Push one element to trigger resizing
    int* val = malloc(sizeof(int));
    *val = 42;
    heap_push(heap, val);
    
    ASSERT_EQ(1, heap_size(heap), "Heap should have size 1 after pushing to zero-capacity heap");
    
    free(val);
    heap_free(heap);
    // Note: Don't free(data) here - heap_free already frees the heap's data array
    printf("Test #7 completed successfully!\n");
}

void test_float_heap() {
    printf("\n=== Test 8: Float Heap (Generic Property Test) ===\n");
    printf("Running test #8...\n");
    current_test_number = 8;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, float_cmp);
    
    // Test with floating point numbers
    float values[] = {3.14f, 2.71f, 1.41f, 1.73f, 0.57f};
    for (int i = 0; i < 5; i++) {
        float* val = malloc(sizeof(float));
        *val = values[i];
        heap_push(heap, val);
    }
    
    ASSERT_EQ(5, heap_size(heap), "Float heap should have size 5");
    
    // Test floating point ordering
    float expected_order[] = {0.57f, 1.41f, 1.73f, 2.71f, 3.14f};
    for (int i = 0; i < 5; i++) {
        float* val = (float*)heap_pop(heap);
        ASSERT_TRUE(val != NULL, "Float pop should return non-NULL");
        ASSERT_TRUE(fabs(*val - expected_order[i]) < 0.001f, "Floats should be in ascending order");
        free(val);
    }
    
    heap_free(heap);
    printf("Test #8 completed successfully!\n");
}

void test_custom_struct_heap() {
    printf("\n=== Test 9: Custom Struct Heap (Generic Property Test) ===\n");
    printf("Running test #9...\n");
    current_test_number = 9;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, person_age_cmp);
    
    // Test with custom Person structs
    Person people[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"Diana", 35}
    };
    
    for (int i = 0; i < 4; i++) {
        Person* person = malloc(sizeof(Person));
        *person = people[i];
        heap_push(heap, person);
    }
    
    ASSERT_EQ(4, heap_size(heap), "Person heap should have size 4");
    
    // Test age-based ordering (youngest first)
    int expected_ages[] = {20, 25, 30, 35};
    for (int i = 0; i < 4; i++) {
        Person* person = (Person*)heap_pop(heap);
        ASSERT_TRUE(person != NULL, "Person pop should return non-NULL");
        ASSERT_EQ(expected_ages[i], person->age, "Persons should be ordered by age");
        free(person);
    }
    
    heap_free(heap);
    printf("Test #9 completed successfully!\n");
}

void test_max_heap_behavior() {
    printf("\n=== Test 10: Max-Heap Behavior (Generic Property Test) ===\n");
    printf("Running test #10...\n");
    current_test_number = 10;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, initial_capacity, int_desc_cmp);
    
    // Test with integers using descending comparison (max-heap behavior)
    int values[] = {10, 50, 30, 80, 20};
    for (int i = 0; i < 5; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(heap, val);
    }
    
    ASSERT_EQ(5, heap_size(heap), "Max-heap should have size 5");
    
    // Test max-heap ordering (largest first)
    int expected_order[] = {80, 50, 30, 20, 10};
    for (int i = 0; i < 5; i++) {
        int* val = (int*)heap_pop(heap);
        ASSERT_TRUE(val != NULL, "Max-heap pop should return non-NULL");
        ASSERT_EQ(expected_order[i], *val, "Max-heap should return largest elements first");
        free(val);
    }
    
    heap_free(heap);
    printf("Test #10 completed successfully!\n");
}

void test_mixed_data_types() {
    printf("\n=== Test 11: Mixed Data Types (Generic Property Test) ===\n");
    printf("Running test #11...\n");
    current_test_number = 11;
    subtest_counter = 0;
    
    // Test that we can create multiple heaps with different data types
    size_t capacity = 3;
    
    // Integer heap
    void** int_data = malloc(capacity * sizeof(void*));
    Heap* int_heap = build_min_heap(int_data, 0, capacity, int_cmp);
    
    // Float heap
    void** float_data = malloc(capacity * sizeof(void*));
    Heap* float_heap = build_min_heap(float_data, 0, capacity, float_cmp);
    
    // String heap
    void** str_data = malloc(capacity * sizeof(void*));
    Heap* str_heap = build_min_heap(str_data, 0, capacity, string_cmp);
    
    // Add elements to each heap
    int* int_val = malloc(sizeof(int));
    *int_val = 42;
    heap_push(int_heap, int_val);
    
    float* float_val = malloc(sizeof(float));
    *float_val = 3.14f;
    heap_push(float_heap, float_val);
    
    char** str_val = malloc(sizeof(char*));
    *str_val = "hello";
    heap_push(str_heap, str_val);
    
    // Verify each heap works independently
    ASSERT_EQ(1, heap_size(int_heap), "Integer heap should have size 1");
    ASSERT_EQ(1, heap_size(float_heap), "Float heap should have size 1");
    ASSERT_EQ(1, heap_size(str_heap), "String heap should have size 1");
    
    // Pop and verify correct types
    int* popped_int = (int*)heap_pop(int_heap);
    ASSERT_EQ(42, *popped_int, "Integer heap should return correct integer");
    free(popped_int);
    
    float* popped_float = (float*)heap_pop(float_heap);
    ASSERT_TRUE(fabs(*popped_float - 3.14f) < 0.001f, "Float heap should return correct float");
    free(popped_float);
    
    char** popped_str = (char**)heap_pop(str_heap);
    ASSERT_TRUE(strcmp(*popped_str, "hello") == 0, "String heap should return correct string");
    free(popped_str);
    
    // Clean up
    heap_free(int_heap);
    heap_free(float_heap);
    heap_free(str_heap);
    printf("Test #11 completed successfully!\n");
}

void test_comparison_function_flexibility() {
    printf("\n=== Test 12: Comparison Function Flexibility (Generic Property Test) ===\n");
    printf("Running test #12...\n");
    current_test_number = 12;
    subtest_counter = 0;
    
    size_t initial_capacity = 4;
    void** data = malloc(initial_capacity * sizeof(void*));
    
    // Test with different comparison functions on same data
    int values[] = {5, 1, 9, 3};
    
    // Test 1: Min-heap (ascending order)
    Heap* min_heap = build_min_heap(data, 0, initial_capacity, int_cmp);
    for (int i = 0; i < 4; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(min_heap, val);
    }
    
    int min_expected[] = {1, 3, 5, 9};
    for (int i = 0; i < 4; i++) {
        int* val = (int*)heap_pop(min_heap);
        ASSERT_EQ(min_expected[i], *val, "Min-heap should return ascending order");
        free(val);
    }
    
    heap_free(min_heap);
    
    // Test 2: Max-heap (descending order) with same data
    void** data2 = malloc(initial_capacity * sizeof(void*));
    Heap* max_heap = build_min_heap(data2, 0, initial_capacity, int_desc_cmp);
    for (int i = 0; i < 4; i++) {
        int* val = malloc(sizeof(int));
        *val = values[i];
        heap_push(max_heap, val);
    }
    
    int max_expected[] = {9, 5, 3, 1};
    for (int i = 0; i < 4; i++) {
        int* val = (int*)heap_pop(max_heap);
        ASSERT_EQ(max_expected[i], *val, "Max-heap should return descending order");
        free(val);
    }
    
    heap_free(max_heap);
    printf("Test #12 completed successfully!\n");
}

int main() {
    printf("Generic Heap Test Suite\n");
    printf("======================\n");
    printf("Running 12 comprehensive test cases (including generic property tests)...\n\n");
    
    test_basic_heap_operations();
    test_empty_heap_operations();
    test_single_element_heap();
    test_heap_resizing();
    test_string_heap();
    test_heap_property_maintenance();
    test_edge_cases();
    
    // Generic property tests
    test_float_heap();
    test_custom_struct_heap();
    test_max_heap_behavior();
    test_mixed_data_types();
    test_comparison_function_flexibility();
    
    printf("\n=== Test Results ===\n");
    printf("Tests passed: %d\n", tests_passed);
    printf("Tests failed: %d\n", tests_failed);
    printf("Total tests: %d\n", tests_passed + tests_failed);
    
    if (tests_failed == 0) {
        printf("\n🎉 All tests passed!\n");
    return 0;
    } else {
        printf("\n❌ Some tests failed!\n");
        return 1;
    }
}