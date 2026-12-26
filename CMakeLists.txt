cmake_minimum_required(VERSION 4.3)
project(pesec C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Werror -pedantic-errors)

add_executable(pesec
        main.c

        source/frontend/token.c
        source/frontend/lexer.c
        source/frontend/parser.c

        source/ast/ast.c
        source/ast/types.c
        source/ast/literal_node.c
        source/ast/binary_node.c
        source/ast/variable_node.c
        source/ast/assignment_node.c
        source/ast/conditional_node.c
        source/ast/definition_node.c
        source/ast/while_node.c
        source/ast/block_node.c
        source/ast/debug_log_node.c
        source/ast/function_node.c
        source/ast/call_node.c

        source/common/string_view.c
        source/common/string.c
        source/common/log.c

        source/runtime/value.c
        source/runtime/variable.c
        source/runtime/function.c
        source/runtime/operations.c
        source/runtime/environment.c
        source/runtime/scope.c
)

target_include_directories(pesec PRIVATE ${CMAKE_SOURCE_DIR})
