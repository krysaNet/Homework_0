cmake_minimum_required(VERSION 4.3)
project(Task20261201)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Task20261201 task_20261201.cpp)

target_sources(Task20261201
        PRIVATE
        FILE_SET CXX_MODULES FILES
        my_hash_map.cppm
)