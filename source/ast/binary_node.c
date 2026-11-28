#include "include/ast/binary_node.h"
#include "include/ast/ast.h"
#include "include/runtime/operations.h"

pesec_node_id_t pesec_binary_node_new(
    pesec_ast_t* restrict ast,
    const pesec_binary_operation_t operation,
    const pesec_node_id_t left,
    const pesec_node_id_t right
)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_BINARY;
    ast->nodes[node_id].data.binary = (pesec_binary_node_t)
    {
        .operation = operation,
        .left = left,
        .right = right,
    };

    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_binary_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_value_t left, right;

    pesec_ast_result_t result = pesec_ast_evaluate(ast, node->data.binary.left, environment, &left);
    if (result != PESEC_AST_RESULT_SUCCESS) return result;

    result = pesec_ast_evaluate(ast, node->data.binary.right, environment, &right);
    if (result != PESEC_AST_RESULT_SUCCESS) return result;

    switch (node->data.binary.operation)
    {
        case PESEC_BINARY_OPERATION_ADD:
            return pesec_value_add(left, right, out)
                       ? PESEC_AST_RESULT_SUCCESS
                       : PESEC_AST_RESULT_OPERATION_FAILURE;
        case PESEC_BINARY_OPERATION_SUB:
            return pesec_value_sub(left, right, out)
                       ? PESEC_AST_RESULT_SUCCESS
                       : PESEC_AST_RESULT_OPERATION_FAILURE;
        case PESEC_BINARY_OPERATION_MUL:
            return pesec_value_mul(left, right, out)
                       ? PESEC_AST_RESULT_SUCCESS
                       : PESEC_AST_RESULT_OPERATION_FAILURE;
        case PESEC_BINARY_OPERATION_DIV:
            return pesec_value_div(left, right, out)
                       ? PESEC_AST_RESULT_SUCCESS
                       : PESEC_AST_RESULT_OPERATION_FAILURE;
        default:
            return PESEC_AST_RESULT_INVALID_OPERATION;
    }
}
