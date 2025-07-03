cmake_minimum_required(VERSION 3.22)
project(generic_heap C)

set(CMAKE_C_STANDARD 11)

add_executable(generic_heap main.c heap.c heap.h)
