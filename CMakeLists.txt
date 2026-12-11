cmake_minimum_required(VERSION 4.3)
project(Trie)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Trie main0.cpp test_trie.cpp)

target_sources(Trie
        PRIVATE
        FILE_SET CXX_MODULES FILES
            my_trie.cppm
)

# На всякий случай - чтобы include искался и через CMake
target_include_directories(Trie PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})