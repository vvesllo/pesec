#include "include/ast/definition_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_definition_node_new(
    pesec_ast_t* restrict ast,
    const pesec_string_view_t name,
    const pesec_node_id_t value_node_id,
    const bool constant
)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_DEFINITION,
        (pesec_node_data_t){
            .definition = (pesec_definition_node_t){
                .name = name,
                .value_node_id = value_node_id,
                .constant = constant,
            },
        }
    );

    return node_id;
}

void pesec_definition_node_destroy(const pesec_definition_node_t* restrict definition_node)
{
    (void)definition_node;
}

pesec_ast_result_t pesec_definition_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    const pesec_ast_result_t result = pesec_ast_evaluate(ast, node->data.definition.value_node_id, environment, out);

    if (result != PESEC_AST_RESULT_SUCCESS) return result;

    if (!pesec_environment_push_variable(
        environment, pesec_variable_new(
            node->data.definition.name,
            *out,
            node->data.definition.constant
        )
    ))
        return PESEC_AST_RESULT_DEFINITION_FAILURE;

    return PESEC_AST_RESULT_SUCCESS;
}
