#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"

static void print_value(const pesec_value_t* restrict value)
{
    constexpr size_t PESEC_VALUE_BUFFER_MAX_CAPACITY = 1024;
    char buffer[PESEC_VALUE_BUFFER_MAX_CAPACITY];

    pesec_value_to_cstr(value, buffer, PESEC_VALUE_BUFFER_MAX_CAPACITY);

    pesec_log("%s", buffer);
}

int main()
{
    static pesec_ast_t ast = {0};

    const pesec_string_view_t name = pesec_string_view_from("sex");

    const pesec_node_id_t conditional = pesec_conditional_node_new(
        &ast,
        pesec_literal_node_new(&ast, pesec_value_new_bool(false)),
        pesec_literal_node_new(&ast, pesec_value_new_number(420)),
        pesec_literal_node_new(&ast, pesec_value_new_number(69))
    );

    const pesec_node_id_t root = pesec_assignment_node_new(&ast, name, conditional);

    pesec_environment_t global_environment = pesec_environment_new();
    pesec_environment_push_scope(&global_environment);

    pesec_environment_push_variable(
        &global_environment,
        pesec_variable_new(name, pesec_value_new_none())
    );

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    pesec_environment_pop_scope(&global_environment);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("execution error: %d (%s)\n", result, pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    pesec_value_t var_value;
    pesec_environment_get(&global_environment, name, &var_value);

    print_value(&var_value);

    print_value(&value);

    return EXIT_SUCCESS;
}
