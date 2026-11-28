#include "include/ast/ast.h"

const char* pesec_ast_result_as_cstr(const pesec_ast_result_t result)
{
    switch (result)
    {
        case PESEC_AST_RESULT_SUCCESS: return "success";
        case PESEC_AST_RESULT_INVALID_NODE_ID: return "invalid node id";
        case PESEC_AST_RESULT_INVALID_LITERAL: return "invalid literal";
        case PESEC_AST_RESULT_INVALID_OPERATION: return "invalid operation";
    }
    return "unknown result";
}

pesec_ast_result_t pesec_ast_evaluate(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t node_id,
    pesec_value_t* restrict out
)
{
    if (node_id == PESEC_NODE_ID_INVALID) return PESEC_AST_RESULT_INVALID_NODE_ID;

    const pesec_node_t* node = &ast->nodes[node_id];
    switch (node->kind)
    {
        case PESEC_NODE_KIND_LITERAL: return pesec_literal_node_evaluate(ast, node, out);
        case PESEC_NODE_KIND_BINARY: return pesec_binary_node_evaluate(ast, node, out);
        default: return PESEC_AST_RESULT_INVALID_NODE_ID;
    }
}
