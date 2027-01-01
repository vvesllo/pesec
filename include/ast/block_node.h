#ifndef PESEC_BLOCK_NODE_H
#define PESEC_BLOCK_NODE_H

#include "include/runtime/value.h"
#include "types.h"
#include "include/runtime/environment.h"

constexpr size_t PESEC_BLOCK_NODE_CAPACITY = 128;

typedef struct pesec_block_node
{
    pesec_node_id_t* node_ids;
    size_t size;
} pesec_block_node_t;

pesec_node_id_t pesec_block_node_new(pesec_ast_t* restrict ast, const pesec_node_id_t* restrict node_ids, size_t size);

void pesec_block_node_destroy(pesec_block_node_t* restrict block_node);

pesec_ast_result_t pesec_block_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_BLOCK_NODE_H
