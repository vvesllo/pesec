cmake_minimum_required(VERSION 4.3)
project(pesec C)

set(CMAKE_C_STANDARD 23)

add_compile_options(-Wall -Wextra -Werror -pedantic-errors)

add_executable(pesec
        main.c
)

target_include_directories(pesec PRIVATE ${CMAKE_SOURCE_DIR})
