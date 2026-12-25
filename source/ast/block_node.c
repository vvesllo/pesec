#include "include/ast/block_node.h"

#include <stdlib.h>
#include <string.h>

#include "include/ast/ast.h"

pesec_node_id_t pesec_block_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t* restrict node_ids,
    const size_t count
)
{
    auto block_node = (pesec_block_node_t){
        .node_ids = {},
        .count = count
    };

    if (count > PESEC_BLOCK_NODE_CAPACITY)
    {
        block_node.node_ids.allocated = (pesec_node_id_t*)calloc(count, sizeof(pesec_node_id_t));
        if (block_node.node_ids.allocated == nullptr)
            return PESEC_NODE_ID_INVALID;
        memcpy(block_node.node_ids.allocated, node_ids, sizeof(pesec_node_id_t) * count);
    }
    else
    {
        memcpy(block_node.node_ids.buffer, node_ids, sizeof(pesec_node_id_t) * count);
    }

    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_BLOCK,
        (pesec_node_data_t){
            .block = block_node,
        }
    );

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

    pesec_ast_result_t result = PESEC_AST_RESULT_SUCCESS;
    *out = pesec_value_new_none();

    const pesec_node_id_t* node_ids = node->data.block.count > PESEC_BLOCK_NODE_CAPACITY
                                          ? node->data.block.node_ids.allocated
                                          : node->data.block.node_ids.buffer;

    for (size_t i = 0; i < node->data.block.count; i++)
    {
        result = pesec_ast_evaluate(ast, node_ids[i], environment, out);
        if (result != PESEC_AST_RESULT_SUCCESS)
            break;
    }

    pesec_environment_pop_scope(environment);

    return result;
}
