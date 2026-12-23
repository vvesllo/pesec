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
    /// valgrind checker:
    // malloc(1);

    pesec_ast_t ast = pesec_ast_new();

    const pesec_node_id_t root = pesec_block_node_new(
        &ast,
        pesec_binary_node_new(
            &ast,
            PESEC_BINARY_OPERATION_ADD,
            pesec_literal_node_new(
                &ast,
                pesec_value_new_string(pesec_string_new("Hello,", 6))
            ),
            pesec_literal_node_new(
                &ast,
                pesec_value_new_string(pesec_string_new(" PESEC!", 7))
            )
        )
    );

    pesec_environment_t global_environment = pesec_environment_new();

    pesec_value_t value = pesec_value_new_none();
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    pesec_environment_destroy(&global_environment);

    pesec_ast_destroy(&ast);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_log("ast evaluating error: %d (%s)", result, pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    print_value(&value);
    pesec_value_decrease_ref(&value);

    return EXIT_SUCCESS;
}
