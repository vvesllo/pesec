#include "include/frontend/parser.h"

#include "include/ast/binary_node.h"
#include "include/ast/literal_node.h"

typedef enum pesec_binding_power
{
    PESEC_BINDING_POWER_NONE,
    PESEC_BINDING_POWER_ADDITIVE,
    PESEC_BINDING_POWER_MULTIPLICATIVE,
} pesec_binding_power_t;

const char* pesec_parser_result_as_cstr(const pesec_parser_result_t result)
{
    switch (result)
    {
        case PESEC_PARSER_RESULT_SUCCESS: return "success";
        case PESEC_PARSER_RESULT_AST_ERROR: return "ast error";
        case PESEC_PARSER_RESULT_UNEXPECTED_TOKEN: return "unexpected token";
    }
    return "unknown result";
}

pesec_parser_t pesec_parser_new(pesec_lexer_t* restrict lexer)
{
    pesec_parser_t parser;

    parser.lexer = lexer;
    pesec_lexer_next(parser.lexer, &parser.current);

    return parser;
}

void pesec_parser_destroy(const pesec_parser_t* restrict parser)
{
    (void)parser;
}

static pesec_binding_power_t pesec_parser_infix_binding_power(const pesec_token_kind_t kind)
{
    switch (kind)
    {
        case PESEC_TOKEN_KIND_PLUS:
        case PESEC_TOKEN_KIND_MINUS:
            return PESEC_BINDING_POWER_ADDITIVE;
        case PESEC_TOKEN_KIND_ASTERISK:
        case PESEC_TOKEN_KIND_SLASH:
            return PESEC_BINDING_POWER_MULTIPLICATIVE;
        default:
            return PESEC_BINDING_POWER_NONE;
    }
}

static pesec_token_t pesec_parser_advance(pesec_parser_t* restrict parser)
{
    const pesec_token_t token = parser->current;
    pesec_lexer_next(parser->lexer, &parser->current);
    return token;
}

[[maybe_unused]] static bool pesec_parser_match(const pesec_parser_t* restrict parser, const pesec_token_kind_t kind)
{
    return parser->current.kind == kind;
}

static pesec_parser_result_t pesec_parser_parse_expression(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id,
    pesec_binding_power_t left_binding_power
);

static pesec_parser_result_t pesec_parser_parse_primary(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
);

pesec_parser_result_t pesec_parser_parse(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
)
{
    return pesec_parser_parse_expression(parser, ast, node_id, PESEC_BINDING_POWER_NONE);
}

static pesec_parser_result_t pesec_parser_parse_expression(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id,
    const pesec_binding_power_t left_binding_power
)
{
    pesec_node_id_t left = PESEC_NODE_ID_INVALID;

    pesec_parser_parse_primary(parser, ast, &left);

    if (left == PESEC_NODE_ID_INVALID)
        return PESEC_PARSER_RESULT_AST_ERROR;

    for (;;)
    {
        const pesec_binding_power_t right_binding_power = pesec_parser_infix_binding_power(parser->current.kind);
        if (right_binding_power == PESEC_BINDING_POWER_NONE || right_binding_power <= left_binding_power)
            break;

        const pesec_token_kind_t op_kind = parser->current.kind;
        pesec_parser_advance(parser);

        pesec_node_id_t right = PESEC_NODE_ID_INVALID;
        pesec_parser_parse_expression(parser, ast, &right, right_binding_power);

        if (right == PESEC_NODE_ID_INVALID)
            return right;

        left = pesec_binary_node_new(ast, pesec_binary_operation_from_token_kind(op_kind), left, right);
    }

    *node_id = left;
    return PESEC_PARSER_RESULT_SUCCESS;
}

static pesec_parser_result_t pesec_parser_parse_primary(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
)
{
    switch (parser->current.kind)
    {
        case PESEC_TOKEN_KIND_NUMBER: {
            const double value = parser->current.data.number;
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_number(value));
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_STRING: {
            const pesec_string_view_t value = parser->current.data.string_view;
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_string(pesec_string_new(value.data, value.size)));
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_PAREN_LEFT: {
            pesec_parser_advance(parser);
            pesec_parser_parse_expression(parser, ast, node_id, PESEC_BINDING_POWER_NONE);

            if (*node_id == PESEC_NODE_ID_INVALID) return PESEC_PARSER_RESULT_AST_ERROR;

            if (!pesec_parser_match(parser, PESEC_TOKEN_KIND_PAREN_RIGHT)) return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;

            pesec_parser_advance(parser);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        default:
            *node_id = PESEC_NODE_ID_INVALID;
            return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;
    }
}
