#include "include/ast/assignment_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_assignment_node_new(
    pesec_ast_t* restrict ast,
    const pesec_node_id_t target_node_id,
    const pesec_node_id_t value_node_id)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_ASSIGNMENT,
        (pesec_node_data_t){
            .assignment = (pesec_assignment_node_t){
                .target_node_id = target_node_id,
                .value_node_id = value_node_id,
            },
        }
    );

    return node_id;
}

void pesec_assignment_node_destroy(const pesec_assignment_node_t* restrict assignment_node)
{
    (void)assignment_node;
}

pesec_ast_result_t pesec_assignment_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    const pesec_node_id_t target_node_id = node->data.assignment.target_node_id;
    const pesec_node_id_t value_node_id = node->data.assignment.value_node_id;

    const pesec_ast_result_t result = pesec_ast_evaluate(ast, value_node_id, environment, out);

    if (result != PESEC_AST_RESULT_SUCCESS) return result;

    pesec_node_t target_node;

    if (!pesec_ast_get_node(ast, target_node_id, &target_node))
        return PESEC_AST_RESULT_ASSIGNMENT_FAILURE;


    switch (target_node.kind)
    {
        case PESEC_NODE_KIND_VARIABLE:
        {
            if (!pesec_environment_set_variable(environment, target_node.data.variable.name, *out))
                return PESEC_AST_RESULT_ASSIGNMENT_FAILURE;
            break;
        }
        default:
            return PESEC_AST_RESULT_ASSIGNMENT_FAILURE;
    }


    return PESEC_AST_RESULT_SUCCESS;
}
