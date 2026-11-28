#include "include/ast/variable_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_variable_node_new(pesec_ast_t* restrict ast, const pesec_string_view_t name)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_VARIABLE;
    ast->nodes[node_id].data.variable = (pesec_variable_node_t)
    {
        .name = name
    };
    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_variable_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_value_t* restrict out,
    const pesec_environment_t* restrict environment
)
{
    (void)ast;
    const pesec_environment_entry_t* entry = pesec_environment_get(
        environment,
        PESEC_ENVIRONMENT_KIND_VARIABLE,
        node->data.variable.name
    );

    if (entry == nullptr) return PESEC_AST_RESULT_VARIABLE_NOT_FOUND;

    *out = entry->data.value;
    return PESEC_AST_RESULT_SUCCESS;
}
