#ifndef PESEC_CALL_NODE_H
#define PESEC_CALL_NODE_H

#include "include/runtime/value.h"
#include "types.h"
#include "include/runtime/environment.h"

typedef struct pesec_call_node
{
    pesec_node_id_t callee_node_id;
} pesec_call_node_t;

pesec_node_id_t pesec_call_node_new(pesec_ast_t* restrict ast, pesec_node_id_t callee_node_id);

void pesec_call_node_destroy(const pesec_call_node_t* restrict call_node);

pesec_ast_result_t pesec_call_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_CALL_NODE_H
