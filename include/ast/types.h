#ifndef PESEC_AST_TYPES_H
#define PESEC_AST_TYPES_H

#include <stddef.h>

typedef size_t pesec_node_id_t;
typedef struct pesec_ast pesec_ast_t;

static constexpr pesec_node_id_t PESEC_AST_CAPACITY = 128;
static constexpr pesec_node_id_t PESEC_NODE_ID_INVALID = (pesec_node_id_t)-1;

typedef struct pesec_node pesec_node_t;

typedef enum pesec_ast_result: char
{
    PESEC_AST_RESULT_SUCCESS = 0,
    PESEC_AST_RESULT_INVALID_NODE_ID,
    PESEC_AST_RESULT_INVALID_LITERAL,
    PESEC_AST_RESULT_INVALID_OPERATION,
    PESEC_AST_RESULT_VARIABLE_NOT_FOUND,
    PESEC_AST_RESULT_ASSIGNMENT_FAILURE,
    PESEC_AST_RESULT_OPERATION_FAILURE,
    PESEC_AST_RESULT_DEFINITION_FAILURE,
    PESEC_AST_RESULT_INVALID_FUNCTION_BODY,
    PESEC_AST_RESULT_INVALID_CALLEE,
    PESEC_AST_RESULT_INVALID_CALLEE_KIND,
    PESEC_AST_RESULT_UNCALLABLE_VALUE,
} pesec_ast_result_t;

#endif // PESEC_AST_TYPES_H
