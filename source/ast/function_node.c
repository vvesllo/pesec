#include "include/ast/function_node.h"
#include "include/ast/ast.h"
#include "include/runtime/function.h"

pesec_node_id_t pesec_function_node_new(pesec_ast_t* restrict ast, const pesec_node_id_t body_node_id)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_FUNCTION,
        (pesec_node_data_t){
            .function = (pesec_function_node_t){
                .body_node_id = body_node_id
            },
        }
    );

    return node_id;
}

void pesec_function_node_destroy(const pesec_function_node_t* restrict function_node)
{
    (void)function_node;
}

pesec_ast_result_t pesec_function_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    const pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    (void)ast;
    (void)environment;

    if (node->data.function.body_node_id == PESEC_NODE_ID_INVALID)
        return PESEC_AST_RESULT_INVALID_FUNCTION_BODY;

    const pesec_function_t function = pesec_function_new(node->data.function.body_node_id);
    *out = pesec_value_new_function(function);
    return PESEC_AST_RESULT_SUCCESS;
}
