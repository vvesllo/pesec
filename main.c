#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"

int main()
{
    static pesec_ast_t ast = {0};

    const pesec_node_id_t condition = pesec_literal_node_new(&ast, pesec_value_new_bool(false));
    const pesec_node_id_t then_body = pesec_literal_node_new(&ast, pesec_value_new_number(420));
    const pesec_node_id_t else_body = pesec_literal_node_new(&ast, pesec_value_new_number(69));

    const pesec_node_id_t root = pesec_conditional_node_new(
        &ast,
        condition,
        then_body,
        else_body
    );

    pesec_environment_t global_environment = pesec_environment_new();

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("execution error: %d (%s)\n", result, pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    constexpr size_t PESEC_VALUE_BUFFER_MAX_CAPACITY = 1024;
    char buffer[PESEC_VALUE_BUFFER_MAX_CAPACITY];

    pesec_value_to_cstr(&value, buffer, PESEC_VALUE_BUFFER_MAX_CAPACITY);

    pesec_log("value: %s\n", buffer);
    return EXIT_SUCCESS;
}
