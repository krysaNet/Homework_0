cmake_minimum_required(VERSION 4.3)
project(List)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(List main0.cpp test_list.cpp)

target_sources(List
        PRIVATE
        FILE_SET CXX_MODULES FILES
            my_list.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(List PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})