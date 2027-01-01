#include "include/ast/debug_log_node.h"
#include "include/ast/ast.h"
#include "include/common/log.h"

pesec_node_id_t pesec_debug_log_node_new(pesec_ast_t* restrict ast, const pesec_node_id_t value_node_id)
{
    const pesec_node_id_t node_id = pesec_ast_push_node(
        ast,
        PESEC_NODE_KIND_DEBUG_LOG,
        (pesec_node_data_t){
            .debug_log = (pesec_debug_log_node_t){
                .value_node_id = value_node_id
            },
        }
    );

    return node_id;
}

void pesec_debug_log_node_destroy(const pesec_debug_log_node_t* restrict debug_log_node)
{
    (void)debug_log_node;
}

pesec_ast_result_t pesec_debug_log_node_evaluate(
    const pesec_ast_t* restrict ast,
    const pesec_node_t* restrict node,
    pesec_environment_t* restrict environment,
    pesec_value_t* restrict out
)
{
    const pesec_ast_result_t result = pesec_ast_evaluate(
        ast,
        node->data.while_.condition,
        environment,
        out
    );

    if (result != PESEC_AST_RESULT_SUCCESS) return result;

    constexpr size_t PESEC_DEBUG_LOG_BUFFER_MAX_CAPACITY = 128;
    char buffer[PESEC_DEBUG_LOG_BUFFER_MAX_CAPACITY];

    pesec_value_to_cstr(out, buffer, PESEC_DEBUG_LOG_BUFFER_MAX_CAPACITY);
    pesec_log("%s", buffer);

    return PESEC_AST_RESULT_SUCCESS;
}
