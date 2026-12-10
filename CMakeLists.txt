cmake_minimum_required(VERSION 4.3)
project(Priority_Queue)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Priority_Queue main0.cpp test_prior_q.cpp)

target_sources(Priority_Queue
        PRIVATE
        FILE_SET CXX_MODULES FILES
            my_heap.cppm
            my_priority_queue.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(Priority_Queue PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})