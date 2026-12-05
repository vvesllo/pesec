#include "include/ast/block_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_block_node_new(pesec_ast_t* restrict ast, const pesec_node_id_t block_node_id)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_BLOCK;
    ast->nodes[node_id].data.block = (pesec_block_node_t){
        .block_node_id = block_node_id
    };
    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_block_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_environment_push_scope(environment);

    const pesec_ast_result_t result = pesec_ast_evaluate(ast, node->data.block.block_node_id, environment, out);

    pesec_environment_pop_scope(environment);

    return result;
}
