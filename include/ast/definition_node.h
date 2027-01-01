#ifndef PESEC_DEFINITION_NODE_H
#define PESEC_DEFINITION_NODE_H

#include "include/runtime/value.h"
#include "include/common/string_view.h"
#include "include/runtime/environment.h"
#include "types.h"

typedef struct pesec_definition_node
{
    pesec_string_view_t name;
    pesec_node_id_t value_node_id;
    bool constant;
} pesec_definition_node_t;

pesec_node_id_t pesec_definition_node_new(
    pesec_ast_t* restrict ast,
    pesec_string_view_t name,
    pesec_node_id_t value_node_id,
    bool constant
);

void pesec_definition_node_destroy(const pesec_definition_node_t* restrict definition_node);

pesec_ast_result_t pesec_definition_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_DEFINITION_NODE_H
