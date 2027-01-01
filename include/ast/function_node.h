#ifndef PESEC_FUNCTION_NODE_H
#define PESEC_FUNCTION_NODE_H

#include "include/runtime/value.h"
#include "types.h"
#include "include/runtime/environment.h"

typedef struct pesec_function_node
{
    pesec_node_id_t body_node_id;
} pesec_function_node_t;

pesec_node_id_t pesec_function_node_new(pesec_ast_t* restrict ast, pesec_node_id_t body_node_id);

void pesec_function_node_destroy(const pesec_function_node_t* restrict function_node);

pesec_ast_result_t pesec_function_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    const pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_FUNCTION_NODE_H