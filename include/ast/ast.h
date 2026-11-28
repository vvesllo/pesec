#ifndef PESEC_AST_H
#define PESEC_AST_H

#include "types.h"
#include "literal_node.h"
#include "binary_node.h"

typedef enum pesec_node_kind: char
{
    PESEC_NODE_KIND_LITERAL,
    PESEC_NODE_KIND_BINARY,
} pesec_node_kind_t;

typedef union pesec_node_data
{
    pesec_literal_node_t literal;
    pesec_binary_node_t binary;
} pesec_node_data_t;

typedef struct pesec_node
{
    pesec_node_kind_t kind;
    pesec_node_data_t data;
} pesec_node_t;

typedef struct pesec_ast
{
    pesec_node_t nodes[PESEC_AST_CAPACITY];
    pesec_node_id_t size;
} pesec_ast_t;

const char* pesec_ast_result_as_cstr(pesec_ast_result_t result);

pesec_ast_result_t pesec_ast_evaluate(pesec_ast_t* restrict ast, pesec_node_id_t node_id, pesec_value_t* restrict out);

#endif // PESEC_AST_H
