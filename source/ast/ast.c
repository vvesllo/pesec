#include "include/ast/ast.h"

#include <stdlib.h>
#include <string.h>


static bool pesec_ast_is_allocated(const pesec_ast_t* restrict ast)
{
    return ast->capacity > PESEC_AST_CAPACITY;
}

static pesec_node_t* pesec_ast_get_nodes(pesec_ast_t* restrict ast)
{
    return pesec_ast_is_allocated(ast)
               ? ast->nodes.allocated
               : ast->nodes.buffer;
}

static const pesec_node_t* pesec_ast_get_const_nodes(const pesec_ast_t* restrict ast)
{
    return pesec_ast_is_allocated(ast)
               ? ast->nodes.allocated
               : ast->nodes.buffer;
}

pesec_ast_t pesec_ast_new()
{
    return (pesec_ast_t){
        .nodes = {},
        .capacity = PESEC_AST_CAPACITY,
        .size = 0,
    };
}

pesec_node_id_t pesec_ast_push_node(
    pesec_ast_t* restrict ast,
    const pesec_node_kind_t kind,
    const pesec_node_data_t data
)
{
    if (ast->size >= ast->capacity)
    {
        const size_t new_capacity = ast->capacity << 1;

        if (pesec_ast_is_allocated(ast))
        {
            const auto new_nodes = (pesec_node_t*)realloc(ast->nodes.allocated, new_capacity * sizeof(pesec_node_t));
            if (!new_nodes) return PESEC_NODE_ID_INVALID;

            ast->nodes.allocated = new_nodes;
        }
        else
        {
            const auto new_nodes = (pesec_node_t*)malloc(new_capacity * sizeof(pesec_node_t));
            if (!new_nodes) return PESEC_NODE_ID_INVALID;

            memcpy(new_nodes, ast->nodes.buffer, ast->size * sizeof(pesec_node_t));
            ast->nodes.allocated = new_nodes;
        }

        ast->capacity = new_capacity;
    }

    const pesec_node_id_t node_id = ast->size;
    pesec_node_t* nodes = pesec_ast_get_nodes(ast);

    nodes[node_id].kind = kind;
    nodes[node_id].data = data;
    ast->size += 1;

    return node_id;
}

bool pesec_ast_get_node(const pesec_ast_t* restrict ast, const pesec_node_id_t node_id, pesec_node_t* restrict out)
{
    if (node_id == PESEC_NODE_ID_INVALID || node_id >= ast->size)
        return false;

    const pesec_node_t* nodes = pesec_ast_get_const_nodes(ast);
    *out = nodes[node_id];

    return true;
}

void pesec_ast_destroy(pesec_ast_t* restrict ast)
{
    if (pesec_ast_is_allocated(ast))
    {
        free(ast->nodes.allocated);
        ast->nodes.allocated = nullptr;
    }

    ast->capacity = PESEC_AST_CAPACITY;
    ast->size = 0;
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
        case PESEC_AST_RESULT_INVALID_FUNCTION_BODY: return "invalid function body";
        case PESEC_AST_RESULT_INVALID_CALLEE: return "invalid callee";
        case PESEC_AST_RESULT_INVALID_CALLEE_KIND: return "invalid callee kind";
        case PESEC_AST_RESULT_UNCALLABLE_VALUE: return "uncallable value";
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
    if (node_id == PESEC_NODE_ID_INVALID || node_id >= ast->size)
        return PESEC_AST_RESULT_INVALID_NODE_ID;

    const pesec_node_t* nodes = pesec_ast_get_const_nodes(ast);
    const pesec_node_t* node = &nodes[node_id];

    switch (node->kind)
    {
        case PESEC_NODE_KIND_LITERAL: return pesec_literal_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_BINARY: return pesec_binary_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_VARIABLE: return pesec_variable_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_ASSIGNMENT: return pesec_assignment_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_CONDITIONAL: return pesec_conditional_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_DEFINITION: return pesec_definition_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_WHILE: return pesec_while_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_BLOCK: return pesec_block_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_DEBUG_LOG: return pesec_debug_log_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_FUNCTION: return pesec_function_node_evaluate(ast, node, environment, out);
        case PESEC_NODE_KIND_CALL: return pesec_call_node_evaluate(ast, node, environment, out);
    }

    return PESEC_AST_RESULT_INVALID_NODE_ID;
}
