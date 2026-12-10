cmake_minimum_required(VERSION 4.3)
project(BST)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BST main0.cpp test_bst.cpp)

target_sources(BST
        PRIVATE
        FILE_SET CXX_MODULES FILES
            my_set.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(BST PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})