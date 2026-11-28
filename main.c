#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"


int main()
{
    static pesec_ast_t ast = {0};

    const pesec_string_view_t name = pesec_string_view_from("sex");

    const pesec_node_id_t new_value = pesec_literal_node_new(&ast, pesec_value_new_i64(420));
    const pesec_node_id_t root = pesec_assignment_node_new(&ast, name, new_value);

    pesec_environment_t global_environment = pesec_environment_new();

    pesec_environment_push(
        &global_environment,
        name,
        (pesec_environment_data_t){.value = pesec_value_new_i64(69)}
    );

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("execution error: %d (%s)\n", result, pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    constexpr size_t PESEC_VALUE_BURGER_MAX_CAPACITY = 1024;
    char burger[PESEC_VALUE_BURGER_MAX_CAPACITY];

    pesec_value_to_cstr(&value, burger, PESEC_VALUE_BURGER_MAX_CAPACITY);

    pesec_log("value: %s\n", burger);
    return EXIT_SUCCESS;
}
