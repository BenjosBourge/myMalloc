cmake_minimum_required(VERSION 3.16)
project(myMalloc C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(myMallocLib myMalloc/myMalloc.c myMalloc/myValgrind.c)

add_executable(myMalloc main.c)

target_link_libraries(myMalloc PRIVATE myMallocLib)