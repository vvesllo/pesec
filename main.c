#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"


int main()
{
    static pesec_ast_t ast = {0};

    const pesec_string_view_t name = pesec_string_view_from("sex");

    const pesec_node_id_t new_value = pesec_literal_node_new(&ast, 420);
    const pesec_node_id_t root = pesec_assignment_node_new(&ast, name, new_value);

    pesec_environment_t global_environment = pesec_environment_new();

    pesec_environment_push(
        &global_environment,
        name,
        (pesec_environment_data_t){.value = 69.f}
    );

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("Execution Error: %s\n", pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    pesec_log("value: %f\n", value);
    return EXIT_SUCCESS;
}
