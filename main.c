#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"

static void print_value(const pesec_value_t* restrict value)
{
    constexpr size_t PESEC_VALUE_BUFFER_MAX_CAPACITY = 128;
    char buffer[PESEC_VALUE_BUFFER_MAX_CAPACITY];

    pesec_value_to_cstr(value, buffer, PESEC_VALUE_BUFFER_MAX_CAPACITY);

    pesec_log("%s", buffer);
}

int main()
{
    pesec_ast_t ast = pesec_ast_new();

    const pesec_string_view_t i_name = pesec_string_view_from("i");
    const pesec_string_view_t sum_name = pesec_string_view_from("sum");

    const pesec_node_id_t i_definition_node = pesec_definition_node_new(
        &ast,
        i_name,
        pesec_literal_node_new(&ast, pesec_value_new_number(10)),
        false
    );

    const pesec_node_id_t sum_definition_node = pesec_definition_node_new(
        &ast,
        sum_name,
        pesec_literal_node_new(&ast, pesec_value_new_number(0)),
        false
    );

    const pesec_node_id_t while_node = pesec_while_node_new(
        &ast,
        pesec_variable_node_new(&ast, i_name),
        pesec_sequence_node_new(
            &ast,
            pesec_assignment_node_new(
                &ast,
                sum_name,
                pesec_binary_node_new(
                    &ast,
                    PESEC_BINARY_OPERATION_ADD,
                    pesec_variable_node_new(&ast, sum_name),
                    pesec_variable_node_new(&ast, i_name)
                )
            ),
            pesec_assignment_node_new(
                &ast,
                i_name,
                pesec_binary_node_new(
                    &ast,
                    PESEC_BINARY_OPERATION_SUB,
                    pesec_variable_node_new(&ast, i_name),
                    pesec_literal_node_new(&ast, pesec_value_new_number(1))
                )
            )
        )
    );

    const pesec_node_id_t root = pesec_block_node_new(
        &ast,
        pesec_sequence_node_new(
            &ast,
            i_definition_node,
            pesec_sequence_node_new(
                &ast,
                sum_definition_node,
                pesec_sequence_node_new(
                    &ast,
                    while_node,
                    pesec_variable_node_new(&ast, sum_name)
                )
            )
        )
    );

    pesec_environment_t global_environment = pesec_environment_new();

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    pesec_environment_destroy(&global_environment);

    pesec_ast_destroy(&ast);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("ast evaluating error: %d (%s)", result, pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    print_value(&value);

    return EXIT_SUCCESS;
}
