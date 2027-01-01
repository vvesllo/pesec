#ifndef PESEC_BINARY_NODE_H
#define PESEC_BINARY_NODE_H

#include "types.h"
#include "include/runtime/environment.h"
#include "include/runtime/value.h"
#include "include/frontend/token.h"

typedef enum pesec_binary_operation
{
    PESEC_BINARY_OPERATION_INVALID,
    PESEC_BINARY_OPERATION_ADD,
    PESEC_BINARY_OPERATION_SUB,
    PESEC_BINARY_OPERATION_MUL,
    PESEC_BINARY_OPERATION_DIV,
} pesec_binary_operation_t;

typedef struct pesec_binary_node
{
    pesec_binary_operation_t operation;
    pesec_node_id_t left;
    pesec_node_id_t right;
} pesec_binary_node_t;

pesec_binary_operation_t pesec_binary_operation_from_token_kind(pesec_token_kind_t token_kind);

pesec_node_id_t pesec_binary_node_new(
    pesec_ast_t* restrict ast,
    pesec_binary_operation_t operation,
    pesec_node_id_t left,
    pesec_node_id_t right
);

void pesec_binary_node_destroy(const pesec_binary_node_t* restrict binary_node);

pesec_ast_result_t pesec_binary_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_BINARY_NODE_H
