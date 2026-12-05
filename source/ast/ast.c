#include "include/ast/ast.h"


pesec_ast_t pesec_ast_new()
{
    return (pesec_ast_t){
        .nodes = {},
        .capacity = PESEC_AST_CAPACITY,
        .size = 0,
    };
}

void pesec_ast_destroy(pesec_ast_t* restrict ast)
{
    ast->capacity = PESEC_AST_CAPACITY;
    ast->size = 0;
    // free allocated memory
}

const char* pesec_ast_result_as_cstr(const pesec_ast_result_t result)
{
    switch (result)
    {
        case PESEC_AST_RESULT_SUCCESS: return "success";
        case PESEC_AST_RESULT_INVALID_NODE_ID: return "invalid node id";
        case PESEC_AST_RESULT_INVALID_LITERAL: return "invalid literal";
        case PESEC_AST_RESULT_INVALID_OPERATION: return "invalid operation";
        case PESEC_AST_RESULT_VARIABLE_NOT_FOUND: return "variable not found";
        case PESEC_AST_RESULT_ASSIGNMENT_FAILURE: return "assignment failure";
        case PESEC_AST_RESULT_OPERATION_FAILURE: return "operation failure";
        case PESEC_AST_RESULT_DEFINITION_FAILURE: return "definition failure";
    }
    return "unknown result";
}

pesec_ast_result_t pesec_ast_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_id_t node_id,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    if (node_id == PESEC_NODE_ID_INVALID) return PESEC_AST_RESULT_INVALID_NODE_ID;

    const pesec_node_t* node = &ast->nodes[node_id];
    switch (node->kind)
    {
        case PESEC_NODE_KIND_LITERAL: return pesec_literal_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_BINARY: return pesec_binary_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_VARIABLE: return pesec_variable_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_ASSIGNMENT: return pesec_assignment_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_SEQUENCE: return pesec_sequence_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_CONDITIONAL: return pesec_conditional_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_DEFINITION: return pesec_definition_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_WHILE: return pesec_while_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_BLOCK: return pesec_block_node_evaluate(ast, node, environment, out);
    }

    return PESEC_AST_RESULT_INVALID_NODE_ID;
}
