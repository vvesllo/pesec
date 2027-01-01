#include "include/ast/conditional_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_conditional_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t condition,
    const pesec_node_id_t then_body,
    const pesec_node_id_t else_body
)
{

    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_CONDITIONAL,
        (pesec_node_data_t){
            .conditional = (pesec_conditional_node_t){
                .condition = condition,
                .then_body = then_body,
                .else_body = else_body,
            },
        }
    );

    return node_id;
}

void pesec_conditional_node_destroy(const pesec_conditional_node_t* restrict conditional_node)
{
    (void)conditional_node;
}

pesec_ast_result_t pesec_conditional_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_environment_push_scope(environment);

    pesec_value_t condition = pesec_value_new_none();
    pesec_ast_result_t result = pesec_ast_evaluate(
        ast,
        node->data.conditional.condition,
        environment,
        &condition
    );

    if (result == PESEC_AST_RESULT_SUCCESS)
    {
        if (pesec_value_get_bool(&condition))
            result = pesec_ast_evaluate(ast, node->data.conditional.then_body, environment, out);
        else if (node->data.conditional.else_body != PESEC_NODE_ID_INVALID)
            result = pesec_ast_evaluate(ast, node->data.conditional.else_body, environment, out);
        else
        {
            *out = pesec_value_new_none();
            result = PESEC_AST_RESULT_SUCCESS;
        }
    }

    pesec_environment_pop_scope(environment);

    return result;
}
