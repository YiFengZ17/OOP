cmake_minimum_required(VERSION 3.10)
project(Assignment07_LRUCache LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Student self-test against src/lru_cache.h.
add_executable(test_student test/test_student.cpp)
target_include_directories(test_student PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_test(NAME lru_cache_student COMMAND test_student)
