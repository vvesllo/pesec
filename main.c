#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"


int main()
{
    static pesec_ast_t ast = {0};

    const pesec_node_id_t left = pesec_literal_node_new(&ast, 2);
    const pesec_node_id_t right = pesec_variable_node_new(&ast, pesec_string_view_from("sex"));

    const pesec_node_id_t root = pesec_binary_node_new(
        &ast,
        PESEC_BINARY_OPERATION_MUL,
        left, right
    );

    pesec_environment_t global_environment = pesec_environment_new();

    pesec_environment_push(
        &global_environment,
        pesec_string_view_from("sex"),
        PESEC_ENVIRONMENT_KIND_VARIABLE,
        (pesec_environment_data_t){.value = 69.f}
    );

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &value, &global_environment);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("Execution Error: %s\n", pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    pesec_log("value: %f\n", value);
    return EXIT_SUCCESS;
}
