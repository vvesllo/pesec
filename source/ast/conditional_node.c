#include "include/ast/conditional_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_conditional_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t condition,
    const pesec_node_id_t then_body,
    const pesec_node_id_t else_body
)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_CONDITIONAL;
    ast->nodes[node_id].data.conditional = (pesec_conditional_node_t){
        .condition = condition,
        .then_body = then_body,
        .else_body = else_body,
    };

    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_conditional_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_value_t condition;

    const pesec_ast_result_t result = pesec_ast_evaluate(
        ast,
        node->data.conditional.condition,
        environment,
        &condition
    );
    if (result != PESEC_AST_RESULT_SUCCESS) return result;

    if (pesec_value_get_bool(&condition))
    {
        return pesec_ast_evaluate(ast, node->data.conditional.then_body, environment, out);
    }
    if (node->data.conditional.else_body != PESEC_NODE_ID_INVALID)
    {
        return pesec_ast_evaluate(ast, node->data.conditional.else_body, environment, out);
    }

    *out = pesec_value_new_none();
    return PESEC_AST_RESULT_SUCCESS;
}
