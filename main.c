#include <stdio.h>

typedef size_t pesec_node_id_t;
typedef double pesec_value_t;

static constexpr pesec_node_id_t PESEC_AST_CAPACITY = 128;
static constexpr pesec_node_id_t PESEC_NODE_INVALID = (pesec_node_id_t)(-1);

typedef struct pesec_literal_node
{
    pesec_value_t value;
} pesec_literal_node_t;

typedef enum pesec_binary_operation
{
    PESEC_BINARY_OPERATION_ADD,
    PESEC_BINARY_OPERATION_SUB,
    PESEC_BINARY_OPERATION_MUL,
    PESEC_BINARY_OPERATION_DIV,
} pesec_binary_operation_t;

typedef struct pesec_binary_node
{
    pesec_binary_operation_t operation;
    pesec_node_id_t left;
    pesec_node_id_t right;
} pesec_binary_node_t;

typedef enum pesec_node_kind: char
{
    PESEC_NODE_KIND_LITERAL,
    PESEC_NODE_KIND_BINARY,
} pesec_node_kind_t;

typedef union pesec_node_data
{
    pesec_literal_node_t literal;
    pesec_binary_node_t binary;
} pesec_node_data_t;

typedef struct pesec_node
{
    pesec_node_kind_t kind;
    pesec_node_data_t data;
} pesec_node_t;

typedef struct pesec_ast
{
    pesec_node_t nodes[PESEC_AST_CAPACITY];
    pesec_node_id_t size;
} pesec_ast_t;

static pesec_node_id_t pesec_literal_node_new(pesec_ast_t* restrict ast, pesec_value_t value);

static pesec_node_id_t pesec_binary_node_new(
    pesec_ast_t* restrict ast,
    pesec_binary_operation_t operation,
    pesec_node_id_t left,
    pesec_node_id_t right
);

static pesec_value_t pesec_ast_evaluate(pesec_ast_t* restrict ast, pesec_node_id_t node_id);

int main()
{
    static pesec_ast_t ast = {0};

    const pesec_node_id_t left = pesec_literal_node_new(&ast, 2);
    const pesec_node_id_t right = pesec_literal_node_new(&ast, 2);

    const pesec_node_id_t root = pesec_binary_node_new(&ast, PESEC_BINARY_OPERATION_ADD, left, right);

    const pesec_value_t value = pesec_ast_evaluate(&ast, root);

    printf("value: %f\n", value);

    return 0;
}

[[maybe_unused]] pesec_node_id_t pesec_literal_node_new(pesec_ast_t* restrict ast, const pesec_value_t value)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_LITERAL;
    ast->nodes[node_id].data.literal = (pesec_literal_node_t){
        .value = value
    };
    ast->size += 1;

    return node_id;
}

[[maybe_unused]] pesec_node_id_t pesec_binary_node_new(
    pesec_ast_t* restrict ast,
    const pesec_binary_operation_t operation,
    const pesec_node_id_t left,
    const pesec_node_id_t right
)
{
    if (ast->size >= PESEC_AST_CAPACITY)
        return PESEC_NODE_INVALID;

    const pesec_node_id_t node_id = ast->size;

    ast->nodes[node_id].kind = PESEC_NODE_KIND_BINARY;
    ast->nodes[node_id].data.binary = (pesec_binary_node_t){
        .operation = operation,
        .left = left,
        .right = right,
    };

    ast->size += 1;

    return node_id;
}

static pesec_value_t pesec_ast_evaluate(pesec_ast_t* restrict ast, const pesec_node_id_t node_id)
{
    const pesec_node_t* node = &ast->nodes[node_id];
    switch (node->kind)
    {
        case PESEC_NODE_KIND_LITERAL: return node->data.literal.value;
        case PESEC_NODE_KIND_BINARY: {
            const pesec_value_t left = pesec_ast_evaluate(ast, node->data.binary.left);
            const pesec_value_t right = pesec_ast_evaluate(ast, node->data.binary.right);
            switch (node->data.binary.operation)
            {
                case PESEC_BINARY_OPERATION_ADD: return left + right;
                case PESEC_BINARY_OPERATION_SUB: return left - right;
                case PESEC_BINARY_OPERATION_MUL: return left * right;
                case PESEC_BINARY_OPERATION_DIV: return left / right;
            }
            return 0;
        }
    }
}
