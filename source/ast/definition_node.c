#include "include/ast/definition_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_definition_node_new(
    pesec_ast_t* restrict ast,
    const pesec_string_view_t name,
    const pesec_node_id_t value_node_id,
    const bool constant
)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_DEFINITION;
    ast->nodes[node_id].data.definition = (pesec_definition_node_t){
        .name = name,
        .value_node_id = value_node_id,
        .constant = constant,
    };
    ast->size += 1;

    return node_id;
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
