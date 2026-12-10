cmake_minimum_required(VERSION 3.21)
project(c-core LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Werror -Wpedantic)
add_executable(array_tests tests/array_tests.c)
