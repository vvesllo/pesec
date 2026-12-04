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
    static pesec_ast_t ast = {0};

    const pesec_string_view_t name = pesec_string_view_from("sex");

    const pesec_node_id_t definition_node = pesec_definition_node_new(
        &ast,
        name,
        pesec_literal_node_new(&ast, pesec_value_new_number(1337)),
        false
    );

    const pesec_node_id_t conditional_node = pesec_conditional_node_new(
        &ast,
        pesec_literal_node_new(&ast, pesec_value_new_bool(true)),
        pesec_literal_node_new(&ast, pesec_value_new_number(420)),
        pesec_literal_node_new(&ast, pesec_value_new_number(69))
    );

    const pesec_node_id_t binary_node = pesec_binary_node_new(
        &ast,
        PESEC_BINARY_OPERATION_ADD,
        pesec_variable_node_new(&ast, name),
        pesec_literal_node_new(&ast, pesec_value_new_number(0.67))
    );

    const pesec_node_id_t root = pesec_sequence_node_new(
        &ast,
        definition_node,
        pesec_sequence_node_new(
            &ast,
            conditional_node,
            binary_node
        )
    );

    pesec_environment_t global_environment = pesec_environment_new();
    pesec_environment_push_scope(&global_environment);

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    pesec_environment_pop_scope(&global_environment);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("execution error: %d (%s)", result, pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    print_value(&value);

    return EXIT_SUCCESS;
}
