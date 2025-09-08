# Generic Heap Test Suite Documentation

## Overview

The Generic Heap Test Suite (`main.c`) is a comprehensive testing framework designed to validate the correctness and robustness of the generic heap implementation. The test suite covers all major functionality, edge cases, and error conditions to ensure the heap behaves correctly under various scenarios.

## Test Framework Features

### Test Infrastructure
- **Automatic Test Tracking**: Counts passed and failed tests automatically
- **Clear Output Format**: Uses ✓ and ✗ symbols for easy visual identification
- **Detailed Error Messages**: Provides specific information about what went wrong
- **Comprehensive Coverage**: Tests all public API functions and edge cases
- **Sub-test Numbering**: Each assertion is numbered with format X.Y (test.subtest)
- **Progress Tracking**: Shows test completion status

### Test Helper Macros
- `ASSERT_EQ(expected, actual, message)`: Verifies equality with detailed error reporting
- `ASSERT_TRUE(condition, message)`: Verifies a condition is true
- `ASSERT_FALSE(condition, message)`: Verifies a condition is false

## Test Categories

### 1. Basic Operations Testing
Tests the fundamental heap operations including:
- Heap creation and initialization
- Push operations with multiple elements
- Pop operations verifying sorted order
- Peek operations for minimum element access
- Size and empty state tracking

### 2. Edge Case Testing
Covers boundary conditions and special cases:
- Empty heap operations
- Single element heap behavior
- Zero capacity initialization
- Operations on empty heaps

### 3. Dynamic Behavior Testing
Validates heap's ability to adapt:
- Automatic resizing when capacity is exceeded
- Heap property maintenance after resizing
- Memory management during growth

### 4. Data Type Flexibility Testing
Demonstrates generic nature:
- Integer heap operations
- String heap operations with alphabetical ordering
- Different comparison functions

### 5. Generic Property Testing (NEW)
Comprehensive validation of generic capabilities:
- **Float Heap**: Floating-point number handling
- **Custom Struct Heap**: Complex data types with field-based comparison
- **Max-Heap Behavior**: Reverse ordering with descending comparison
- **Mixed Data Types**: Multiple heaps with different types simultaneously
- **Comparison Function Flexibility**: Same data with different ordering functions

### 6. Correctness Verification
Ensures heap invariants are maintained:
- Min-heap property validation
- Parent-child relationship verification
- Sorted order guarantee

## Running the Tests

### Compilation
```bash
# Using CMake (recommended)
mkdir build && cd build
cmake ..
make

# Or compile directly
gcc -o heap_tests main.c heap.c -std=c99 -Wall -Wextra
```

### Execution
```bash
# Run all tests
./heap_tests

# Expected output format:
# Generic Heap Test Suite
# ======================
# Running 12 comprehensive test cases (including generic property tests)...
# 
# === Test 1: Basic Heap Operations ===
# Running test #1...
# ✓ Sub-test 1.1: Heap creation should succeed
# ✓ Sub-test 1.2: New heap should be empty
# ...
# Test #1 completed successfully!
# 
# === Test 8: Float Heap (Generic Property Test) ===
# Running test #8...
# ✓ Sub-test 8.1: Float heap should have size 5
# ...
# Test #8 completed successfully!
# 
# === Test Results ===
# Tests passed: 47
# Tests failed: 0
# Total tests: 47
# 
# 🎉 All tests passed!
```

## Test Results Interpretation

### Success Indicators
- **✓ Green Checkmarks**: Indicate successful test assertions
- **Final Summary**: Shows total passed/failed counts
- **🎉 Celebration**: Appears when all tests pass

### Failure Indicators
- **✗ Red X Marks**: Indicate failed test assertions
- **Error Details**: Shows expected vs actual values
- **❌ Warning**: Appears when any tests fail

## Memory Management

The test suite properly manages memory by:
- Allocating memory for test data
- Freeing all allocated elements after popping
- Cleaning up heap structures
- Avoiding memory leaks

## Extending the Test Suite

### Adding New Tests
1. Create a new test function following the naming convention `test_*()`
2. Use the provided assertion macros for validation
3. Add the test function call to `main()`
4. Ensure proper memory cleanup

### Example Test Function Template
```c
void test_new_functionality() {
    printf("\n=== Test X: New Functionality ===\n");
    
    // Setup
    size_t capacity = 4;
    void** data = malloc(capacity * sizeof(void*));
    Heap* heap = build_min_heap(data, 0, capacity, int_cmp);
    
    // Test operations
    ASSERT_TRUE(heap != NULL, "Heap creation should succeed");
    
    // Add your specific test logic here
    
    // Cleanup
    heap_free(heap);
    free(data);
}
```

## Integration with CI/CD

The test suite is designed to integrate with continuous integration systems:
- Returns exit code 0 on success, 1 on failure
- Provides clear, parseable output
- Covers all critical functionality
- Runs quickly for fast feedback

## Dependencies

- Standard C library (`stdio.h`, `stdlib.h`, `string.h`)
- Custom heap implementation (`heap.h`, `heap.c`)
- C99 standard compliance

## Performance Considerations

The test suite is designed for correctness verification rather than performance testing. For performance benchmarks, consider:
- Timing heap operations with large datasets
- Memory usage profiling
- Stress testing with millions of elements
- Comparison with other heap implementations

## Troubleshooting

### Common Issues
1. **Compilation Errors**: Ensure all source files are present and C99 standard is used
2. **Memory Errors**: Check that all allocated memory is properly freed
3. **Test Failures**: Review heap implementation for correctness issues

### Debug Tips
- Use debugger to step through failing tests
- Add additional print statements for debugging
- Verify heap property manually for complex cases
- Check memory allocation patterns

## Future Enhancements

Potential improvements to the test suite:
- Property-based testing with random inputs
- Performance benchmarking tests
- Stress testing with large datasets
- Integration with external testing frameworks
- Code coverage analysis
- Automated test report generation
