cmake_minimum_required(VERSION 4.3)
project(SegTree)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SegTree main0.cpp test_seg_tree.cpp)

target_sources(SegTree
        PRIVATE
        FILE_SET CXX_MODULES FILES
            my_segment_tree.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(SegTree PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})