#include <stdio.h>
#include <stdlib.h>

#include "include/ast/ast.h"

int main()
{
    static pesec_ast_t ast = {0};

    const pesec_node_id_t two = pesec_literal_node_new(&ast, 2);

    const pesec_node_id_t root = pesec_binary_node_new(
        &ast,
        PESEC_BINARY_OPERATION_ADD,
        two,
        pesec_binary_node_new(
            &ast,
            PESEC_BINARY_OPERATION_MUL,
            two,
            two
        )
    );

    pesec_value_t value;
    const pesec_ast_result_t result = pesec_ast_evaluate(&ast, root, &value);

    if (result != PESEC_AST_RESULT_SUCCESS)
    {
        printf("Execution Error: %s\n", pesec_ast_result_as_cstr(result));
        return EXIT_FAILURE;
    }

    printf("value: %f\n", value);

    return EXIT_SUCCESS;
}
