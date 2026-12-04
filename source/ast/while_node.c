#include "include/ast/while_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_while_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t condition,
    const pesec_node_id_t loop_body
)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_WHILE;
    ast->nodes[node_id].data.while_ = (pesec_while_node_t){
        .condition = condition,
        .loop_body = loop_body,
    };

    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_while_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_environment_push_scope(environment);

    pesec_value_t condition;

    pesec_ast_result_t result = pesec_ast_evaluate(
        ast,
        node->data.while_.condition,
        environment,
        &condition
    );

    if (result == PESEC_AST_RESULT_SUCCESS)
    {
        while (pesec_value_get_bool(&condition))
        {
            result = pesec_ast_evaluate(
                ast,
                node->data.while_.condition,
                environment,
                &condition
            );

            if (result != PESEC_AST_RESULT_SUCCESS) break;

            result = pesec_ast_evaluate(ast, node->data.while_.loop_body, environment, out);

            if (result != PESEC_AST_RESULT_SUCCESS) break;
        }
    }

    pesec_environment_pop_scope(environment);

    *out = pesec_value_new_none();
    return result;
}
