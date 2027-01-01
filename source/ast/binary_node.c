#include "include/ast/binary_node.h"
#include "include/ast/ast.h"
#include "include/runtime/operations.h"

pesec_binary_operation_t pesec_binary_operation_from_token_kind(const pesec_token_kind_t token_kind)
{
    switch (token_kind)
    {
        case PESEC_TOKEN_KIND_PLUS: return PESEC_BINARY_OPERATION_ADD;
        case PESEC_TOKEN_KIND_MINUS: return PESEC_BINARY_OPERATION_SUB;
        case PESEC_TOKEN_KIND_ASTERISK: return PESEC_BINARY_OPERATION_MUL;
        case PESEC_TOKEN_KIND_SLASH: return PESEC_BINARY_OPERATION_DIV;
        default: return PESEC_BINARY_OPERATION_INVALID;
    }
}

pesec_node_id_t pesec_binary_node_new(
    pesec_ast_t* restrict ast,
    const pesec_binary_operation_t operation,
    const pesec_node_id_t left,
    const pesec_node_id_t right
)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_BINARY,
        (pesec_node_data_t){
            .binary = (pesec_binary_node_t){
                .operation = operation,
                .left = left,
                .right = right,
            },
        }
    );

    return node_id;
}

void pesec_binary_node_destroy(const pesec_binary_node_t* restrict binary_node)
{
    (void)binary_node;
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
    if (result != PESEC_AST_RESULT_SUCCESS) goto finnish;

    result = pesec_ast_evaluate(ast, node->data.binary.right, environment, &right);
    if (result != PESEC_AST_RESULT_SUCCESS) goto finnish;

    switch (node->data.binary.operation)
    {
        case PESEC_BINARY_OPERATION_ADD:
            result = pesec_value_add(&left, &right, out)
                         ? PESEC_AST_RESULT_SUCCESS
                         : PESEC_AST_RESULT_OPERATION_FAILURE;
            break;
        case PESEC_BINARY_OPERATION_SUB:
            result = pesec_value_sub(&left, &right, out)
                         ? PESEC_AST_RESULT_SUCCESS
                         : PESEC_AST_RESULT_OPERATION_FAILURE;
            break;
        case PESEC_BINARY_OPERATION_MUL:
            result = pesec_value_mul(&left, &right, out)
                         ? PESEC_AST_RESULT_SUCCESS
                         : PESEC_AST_RESULT_OPERATION_FAILURE;
            break;
        case PESEC_BINARY_OPERATION_DIV:
            result = pesec_value_div(&left, &right, out)
                         ? PESEC_AST_RESULT_SUCCESS
                         : PESEC_AST_RESULT_OPERATION_FAILURE;
            break;
        case PESEC_BINARY_OPERATION_INVALID:
        default:
            *out = pesec_value_new_none();
            result = PESEC_AST_RESULT_INVALID_OPERATION;
            break;
    }

finnish:

    pesec_value_decrease_ref(&left);
    pesec_value_decrease_ref(&right);

    return result;
}
