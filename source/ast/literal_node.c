#include "include/ast/literal_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_literal_node_new(pesec_ast_t* restrict ast, const pesec_value_t value)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_LITERAL,
        (pesec_node_data_t){
            .literal = (pesec_literal_node_t){
                .value = value
            },
        }
    );

    return node_id;
}

void pesec_literal_node_destroy(const pesec_literal_node_t* restrict literal_node)
{
    (void)literal_node;
}

pesec_ast_result_t pesec_literal_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    const pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    (void)ast;
    (void)environment;
    *out = node->data.literal.value;
    return PESEC_AST_RESULT_SUCCESS;
}
