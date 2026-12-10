cmake_minimum_required(VERSION 4.3)
project(HashMap)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(HashMap main0.cpp test_hash_map.cpp)

target_sources(HashMap
        PRIVATE
        FILE_SET CXX_MODULES FILES
        my_hash_map.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(HashMap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})