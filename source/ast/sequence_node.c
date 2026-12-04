#include "include/ast/sequence_node.h"
#include "include/ast/ast.h"

pesec_node_id_t pesec_sequence_node_new(pesec_ast_t* restrict ast, pesec_node_id_t body, pesec_node_id_t next)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_ID_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_SEQUENCE;
    ast->nodes[node_id].data.sequence = (pesec_sequence_node_t){
        .body = body,
        .next = next,
    };
    ast->size += 1;

    return node_id;
}

pesec_ast_result_t pesec_sequence_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    pesec_ast_result_t result = pesec_ast_evaluate(ast, node->data.sequence.body, environment, out);
    pesec_node_id_t next = node->data.sequence.next;

    while (next != PESEC_NODE_ID_INVALID)
    {
        const pesec_node_t* next_node = &ast->nodes[next];

        if (next_node->kind != PESEC_NODE_KIND_SEQUENCE)
            return pesec_ast_evaluate(ast, next, environment, out);

        result = pesec_ast_evaluate(ast, next_node->data.sequence.body, environment, out);
        next = next_node->data.sequence.next;
    }

    return result;
}
