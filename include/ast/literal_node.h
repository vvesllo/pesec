#ifndef PESEC_LITERAL_NODE_H
#define PESEC_LITERAL_NODE_H

#include "include/runtime/value.h"
#include "types.h"
#include "include/runtime/environment.h"

typedef struct pesec_literal_node
{
    pesec_value_t value;
} pesec_literal_node_t;

pesec_node_id_t pesec_literal_node_new(pesec_ast_t* restrict ast, pesec_value_t value);

void pesec_literal_node_destroy(const pesec_literal_node_t* restrict literal_node);

pesec_ast_result_t pesec_literal_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    const pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_LITERAL_NODE_H