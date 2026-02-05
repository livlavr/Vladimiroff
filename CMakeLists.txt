cmake_minimum_required(VERSION 3.11)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(BitonicSort LANGUAGES CXX)

option(SANITIZE "Enable sanitizers" OFF)

add_compile_options(
    $<$<BOOL:${SANITIZE}>:-fsanitize=address,undefined>
)
add_link_options(
    $<$<BOOL:${SANITIZE}>:-fsanitize=address,undefined>
)

add_executable(bitonic_sort src/main.cpp)
target_include_directories(bitonic_sort PRIVATE
    ${CMAKE_SOURCE_DIR}/src/BitonicSort
)
