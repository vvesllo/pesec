#include "include/ast/variable_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_variable_node_new(pesec_ast_t* restrict ast, const pesec_string_view_t name)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_VARIABLE,
        (pesec_node_data_t){
            .variable = (pesec_variable_node_t){
                .name = name,
            },
        }
    );

    return node_id;
}

void pesec_variable_node_destroy(const pesec_variable_node_t* restrict variable_node)
{
    (void)variable_node;
}

pesec_ast_result_t pesec_variable_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    const pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    (void)ast;

    return pesec_environment_get(environment, node->data.variable.name, out)
               ? PESEC_AST_RESULT_SUCCESS
               : PESEC_AST_RESULT_VARIABLE_NOT_FOUND;
}
