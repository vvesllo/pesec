#ifndef PESEC_AST_H
#define PESEC_AST_H

#include "types.h"
#include "literal_node.h"
#include "binary_node.h"
#include "variable_node.h"
#include "assignment_node.h"
#include "conditional_node.h"
#include "definition_node.h"
#include "block_node.h"
#include "while_node.h"
#include "debug_log_node.h"
#include "function_node.h"
#include "call_node.h"
#include "include/runtime/environment.h"

typedef enum pesec_node_kind: char
{
    PESEC_NODE_KIND_LITERAL,
    PESEC_NODE_KIND_BINARY,
    PESEC_NODE_KIND_VARIABLE,
    PESEC_NODE_KIND_DEFINITION,
    PESEC_NODE_KIND_ASSIGNMENT,
    PESEC_NODE_KIND_BLOCK,
    PESEC_NODE_KIND_CONDITIONAL,
    PESEC_NODE_KIND_WHILE,
    PESEC_NODE_KIND_DEBUG_LOG,
    PESEC_NODE_KIND_FUNCTION,
    PESEC_NODE_KIND_CALL,
} pesec_node_kind_t;

typedef union pesec_node_data
{
    pesec_literal_node_t literal;
    pesec_binary_node_t binary;
    pesec_variable_node_t variable;
    pesec_definition_node_t definition;
    pesec_assignment_node_t assignment;
    pesec_block_node_t block;
    pesec_conditional_node_t conditional;
    pesec_while_node_t while_;
    pesec_debug_log_node_t debug_log;
    pesec_function_node_t function;
    pesec_call_node_t call;
} pesec_node_data_t;

typedef struct pesec_node
{
    pesec_node_kind_t kind;
    pesec_node_data_t data;
} pesec_node_t;

typedef struct pesec_ast
{
    union
    {
        pesec_node_t* allocated;
        pesec_node_t buffer[PESEC_AST_CAPACITY];
    } nodes;

    pesec_node_id_t capacity;
    pesec_node_id_t size;
} pesec_ast_t;

pesec_ast_t pesec_ast_new();

pesec_node_id_t pesec_ast_push_node(pesec_ast_t* restrict ast, pesec_node_kind_t kind, pesec_node_data_t data);

bool pesec_ast_get_node(const pesec_ast_t* restrict ast, pesec_node_id_t node_id, pesec_node_t* restrict out);

void pesec_ast_destroy(pesec_ast_t* restrict ast);

const char* pesec_ast_result_as_cstr(pesec_ast_result_t result);

pesec_ast_result_t pesec_ast_evaluate(
    const pesec_ast_t* restrict ast,
    pesec_node_id_t node_id,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
);

#endif // PESEC_AST_H
