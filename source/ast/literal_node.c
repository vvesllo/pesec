#include "include/ast/literal_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_literal_node_new(pesec_ast_t* restrict ast, const pesec_value_t value)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_LITERAL;
    ast->nodes[node_id].data.literal = (pesec_literal_node_t)
    {
        .value = value
    };
    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_literal_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    const pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    (void)ast;
    (void)environment;
    *out = node->data.literal.value;
    return PESEC_AST_RESULT_SUCCESS;
}
