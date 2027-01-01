#include "include/ast/while_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_while_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t condition,
    const pesec_node_id_t loop_body
)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_WHILE,
        (pesec_node_data_t){
            .while_ = (pesec_while_node_t){
                .condition = condition,
                .loop_body = loop_body,
            },
        }
    );

    return node_id;
}

void pesec_while_node_destroy(const pesec_while_node_t* restrict while_node)
{
    (void)while_node;
}

pesec_ast_result_t pesec_while_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_environment_push_scope(environment);

    pesec_value_t condition = pesec_value_new_none();
    pesec_ast_result_t result;

    while (true)
    {
        result = pesec_ast_evaluate(
            ast,
            node->data.while_.condition,
            environment,
            &condition
        );

        if (result != PESEC_AST_RESULT_SUCCESS) break;

        if (!pesec_value_get_bool(&condition))
        {
            result = PESEC_AST_RESULT_SUCCESS;
            break;
        }

        result = pesec_ast_evaluate(
            ast,
            node->data.while_.loop_body,
            environment,
            out
        );

        if (result != PESEC_AST_RESULT_SUCCESS) break;
    }

    pesec_environment_pop_scope(environment);
    *out = pesec_value_new_none();

    return result;
}
