cmake_minimum_required(VERSION 4.3)
project(Stack)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Stack main0.cpp test_stack.cpp)

target_sources(Stack
        PRIVATE
        FILE_SET CXX_MODULES FILES
            my_stack.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(Stack PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})