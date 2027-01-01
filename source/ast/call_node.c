#include "include/ast/call_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_call_node_new(pesec_ast_t* restrict ast, const pesec_node_id_t callee_node_id)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_CALL,
        (pesec_node_data_t){
            .call = (pesec_call_node_t){
                .callee_node_id = callee_node_id
            },
        }
    );

    return node_id;
}

void pesec_call_node_destroy(const pesec_call_node_t* restrict call_node)
{
    (void)call_node;
}

pesec_ast_result_t pesec_call_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    const pesec_call_node_t* call_node = &node->data.call;

    if (call_node->callee_node_id == PESEC_NODE_ID_INVALID)
        return PESEC_AST_RESULT_INVALID_CALLEE;

    pesec_value_t callee_value;
    pesec_ast_result_t result = pesec_ast_evaluate(
        ast,
        call_node->callee_node_id,
        environment,
        &callee_value
    );
    if (result != PESEC_AST_RESULT_SUCCESS)
        return result;

    if (callee_value.kind != PESEC_VALUE_KIND_FUNCTION)
        return PESEC_AST_RESULT_UNCALLABLE_VALUE;

    result = pesec_ast_evaluate(
        ast,
        callee_value.data.function.body_node_id,
        environment,
        out
    );

    return result;
}
