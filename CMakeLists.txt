cmake_minimum_required(VERSION 4.3)
project(Post)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Post main0.cpp test_message_sending.cpp)

target_sources(Post
        PRIVATE
        FILE_SET CXX_MODULES FILES
        message_sending.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(Post PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})