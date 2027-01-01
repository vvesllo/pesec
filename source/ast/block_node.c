#include "include/ast/block_node.h"

#include <stdlib.h>
#include <string.h>

#include "include/ast/ast.h"

pesec_node_id_t pesec_block_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t* restrict node_ids,
    const size_t size
)
{
    auto block_node = (pesec_block_node_t){
        .node_ids = {},
        .size = size
    };

    block_node.node_ids = (pesec_node_id_t*)calloc(size, sizeof(pesec_node_id_t));
    if (block_node.node_ids == nullptr)
        return PESEC_NODE_ID_INVALID;
    memcpy(block_node.node_ids, node_ids, sizeof(pesec_node_id_t) * size);

    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_BLOCK,
        (pesec_node_data_t){
            .block = block_node,
        }
    );

    return node_id;
}

void pesec_block_node_destroy(pesec_block_node_t* restrict block_node)
{
    free(block_node->node_ids);
    block_node->node_ids = nullptr;
    block_node->size = 0;
}

pesec_ast_result_t pesec_block_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_environment_push_scope(environment);

    pesec_ast_result_t result = PESEC_AST_RESULT_SUCCESS;
    *out = pesec_value_new_none();

    for (size_t i = 0; i < node->data.block.size; i++)
    {
        result = pesec_ast_evaluate(ast, node->data.block.node_ids[i], environment, out);
        if (result != PESEC_AST_RESULT_SUCCESS)
            break;
    }

    pesec_environment_pop_scope(environment);

    return result;
}
