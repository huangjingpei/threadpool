cmake_minimum_required(VERSION 3.10)
project(ThreadPool VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find threads package
find_package(Threads REQUIRED)

# Include directories
include_directories(core)
include_directories(.)

# Core C library
add_library(thpool STATIC core/thpool.c)
target_link_libraries(thpool PRIVATE Threads::Threads)

# CPP Wrapper library
add_library(CPPThreadPool STATIC CPPThreadPool.cpp)
target_link_libraries(CPPThreadPool PUBLIC thpool)

# Example executable (C)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/example.c")
    add_executable(example_c example.c)
    target_link_libraries(example_c thpool)
endif()

# Test Pause/Resume (C++)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test_pause_resume.cpp")
    add_executable(test_pause_resume test_pause_resume.cpp)
    target_link_libraries(test_pause_resume CPPThreadPool)
endif()
