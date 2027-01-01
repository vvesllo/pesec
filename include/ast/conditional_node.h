#ifndef PESEC_CONDITIONAL_NODE_H
#define PESEC_CONDITIONAL_NODE_H

#include "types.h"
#include "include/runtime/environment.h"
#include "include/runtime/value.h"

typedef struct pesec_conditional_node
{
    pesec_node_id_t condition;
    pesec_node_id_t then_body;
    pesec_node_id_t else_body;
} pesec_conditional_node_t;

pesec_node_id_t pesec_conditional_node_new(
    pesec_ast_t* restrict ast,
    pesec_node_id_t condition,
    pesec_node_id_t then_body,
    pesec_node_id_t else_body
);

void pesec_conditional_node_destroy(const pesec_conditional_node_t* restrict conditional_node);

pesec_ast_result_t pesec_conditional_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_CONDITIONAL_NODE_H
