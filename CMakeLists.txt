cmake_minimum_required(VERSION 3.22)
project(generic_heap C)

set(CMAKE_C_STANDARD 99)

# Build the test suite
add_executable(heap_tests main.c heap.c)

# Optional: Build a simple example (if you want to keep a demo)
# add_executable(heap_example example.c heap.c)



