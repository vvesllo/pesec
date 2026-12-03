#ifndef PESEC_SEQUENCE_NODE_H
#define PESEC_SEQUENCE_NODE_H

#include "include/runtime/value.h"
#include "types.h"
#include "include/runtime/environment.h"

typedef struct pesec_sequence_node
{
    pesec_node_id_t body;
    pesec_node_id_t next;
} pesec_sequence_node_t;

pesec_node_id_t pesec_sequence_node_new(pesec_ast_t* restrict ast, pesec_node_id_t body, pesec_node_id_t next);

pesec_ast_result_t pesec_sequence_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_SEQUENCE_NODE_H