#include "include/frontend/parser.h"

#include <stdlib.h>
#include <string.h>

#include "include/ast/assignment_node.h"
#include "include/ast/binary_node.h"
#include "include/ast/block_node.h"
#include "include/ast/call_node.h"
#include "include/ast/conditional_node.h"
#include "include/ast/debug_log_node.h"
#include "include/ast/definition_node.h"
#include "include/ast/function_node.h"
#include "include/ast/literal_node.h"
#include "include/ast/variable_node.h"
#include "include/ast/while_node.h"
#include "include/common/log.h"

[[maybe_unused]] static void pesec_parser_print_token(const pesec_token_t* restrict token)
{
    constexpr size_t PESEC_TOKEN_BUFFER_MAX_CAPACITY = 128;
    char buffer[PESEC_TOKEN_BUFFER_MAX_CAPACITY];

    pesec_token_to_cstr(token, buffer, PESEC_TOKEN_BUFFER_MAX_CAPACITY);

    pesec_log("%s", buffer);
}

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
        case PESEC_PARSER_RESULT_AST_INVALID_NODE_ID: return "ast error: invalid node id";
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

static bool pesec_parser_match(const pesec_parser_t* restrict parser, const pesec_token_kind_t kind)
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

static pesec_parser_result_t pesec_parser_parse_postfix(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
);

static pesec_parser_result_t pesec_parser_parse_block(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id,
    pesec_token_kind_t terminator_kind
);

pesec_parser_result_t pesec_parser_parse(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
)
{
    return pesec_parser_parse_block(parser, ast, node_id, PESEC_TOKEN_KIND_EOF);
}

static pesec_parser_result_t pesec_parser_parse_expression(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id,
    const pesec_binding_power_t left_binding_power
)
{
    pesec_node_id_t left = PESEC_NODE_ID_INVALID;

    pesec_parser_result_t result = pesec_parser_parse_primary(parser, ast, &left);

    if (result != PESEC_PARSER_RESULT_SUCCESS)
    {
        pesec_log("failed to parse primary token");
        pesec_parser_print_token(&parser->current);

        return result;
    }

    result = pesec_parser_parse_postfix(parser, ast, &left);

    if (result != PESEC_PARSER_RESULT_SUCCESS)
    {
        pesec_log("failed to parse postfix token");
        pesec_parser_print_token(&parser->current);
        return result;
    }

    for (;;)
    {
        const pesec_binding_power_t right_binding_power = pesec_parser_infix_binding_power(parser->current.kind);
        if (right_binding_power == PESEC_BINDING_POWER_NONE || right_binding_power <= left_binding_power)
            break;

        const pesec_token_kind_t op_kind = parser->current.kind;
        pesec_parser_advance(parser);

        pesec_node_id_t right = PESEC_NODE_ID_INVALID;
        result = pesec_parser_parse_expression(parser, ast, &right, right_binding_power);

        if (result != PESEC_PARSER_RESULT_SUCCESS)
            return result;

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
        case PESEC_TOKEN_KIND_NUMBER:
        {
            const double value = parser->current.data.number;
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_number(value));
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_STRING:
        {
            const pesec_string_view_t value = parser->current.data.string_view;
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_string(pesec_string_new(value.data, value.size)));
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_NONE:
        {
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_none());
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_TRUE:
        {
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_bool(true));
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_FALSE:
        {
            pesec_parser_advance(parser);
            *node_id = pesec_literal_node_new(ast, pesec_value_new_bool(false));
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_IDENTIFIER:
        {
            const pesec_string_view_t name = parser->current.data.string_view;
            pesec_parser_advance(parser);
            *node_id = pesec_variable_node_new(ast, name);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_PAREN_LEFT:
        {
            pesec_parser_advance(parser);
            const pesec_parser_result_t result = pesec_parser_parse_expression(
                parser, ast, node_id, PESEC_BINDING_POWER_NONE
            );

            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            if (!pesec_parser_match(parser, PESEC_TOKEN_KIND_PAREN_RIGHT)) return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;

            pesec_parser_advance(parser);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_BRACE_LEFT:
        {
            pesec_parser_advance(parser);
            const pesec_parser_result_t result = pesec_parser_parse_block(
                parser, ast, node_id, PESEC_TOKEN_KIND_BRACE_RIGHT
            );

            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            if (!pesec_parser_match(parser, PESEC_TOKEN_KIND_BRACE_RIGHT)) return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;

            pesec_parser_advance(parser);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_LET:
        {
            pesec_parser_advance(parser);

            if (!pesec_parser_match(parser, PESEC_TOKEN_KIND_IDENTIFIER))
                return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;

            const pesec_string_view_t name = parser->current.data.string_view;
            pesec_parser_advance(parser);

            if (pesec_parser_match(parser, PESEC_TOKEN_KIND_COLON))
            {
                pesec_parser_advance(parser);
                pesec_node_id_t value_node_id;

                const pesec_parser_result_t result = pesec_parser_parse_expression(
                    parser, ast,
                    &value_node_id,
                    PESEC_BINDING_POWER_NONE
                );
                if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

                *node_id = pesec_definition_node_new(ast, name, value_node_id, true);
                return PESEC_PARSER_RESULT_SUCCESS;
            }

            if (pesec_parser_match(parser, PESEC_TOKEN_KIND_EQUAL))
            {
                pesec_parser_advance(parser);
                pesec_node_id_t value_node_id = PESEC_NODE_ID_INVALID;

                const pesec_parser_result_t result = pesec_parser_parse_expression(
                    parser, ast,
                    &value_node_id,
                    PESEC_BINDING_POWER_NONE
                );
                if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

                *node_id = pesec_definition_node_new(ast, name, value_node_id, false);
                return PESEC_PARSER_RESULT_SUCCESS;
            }

            *node_id = pesec_definition_node_new(
                ast, name,
                pesec_literal_node_new(ast, pesec_value_new_none()),
                false
            );
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_IF:
        {
            pesec_parser_advance(parser);
            pesec_node_id_t condition_node_id;
            pesec_node_id_t then_body_node_id;
            pesec_node_id_t else_body_node_id = PESEC_NODE_ID_INVALID;

            pesec_parser_result_t result = PESEC_PARSER_RESULT_SUCCESS;

            result = pesec_parser_parse_expression(parser, ast, &condition_node_id, PESEC_BINDING_POWER_NONE);
            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            result = pesec_parser_parse_expression(parser, ast, &then_body_node_id, PESEC_BINDING_POWER_NONE);
            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            if (pesec_parser_match(parser, PESEC_TOKEN_KIND_KEYWORD_ELSE))
            {
                pesec_parser_advance(parser);
                result = pesec_parser_parse_expression(parser, ast, &else_body_node_id, PESEC_BINDING_POWER_NONE);
                if (result != PESEC_PARSER_RESULT_SUCCESS) return result;
            }

            *node_id = pesec_conditional_node_new(ast, condition_node_id, then_body_node_id, else_body_node_id);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_WHILE:
        {
            pesec_parser_advance(parser);
            pesec_node_id_t condition_node_id;
            pesec_node_id_t loop_body_node_id;

            pesec_parser_result_t result = PESEC_PARSER_RESULT_SUCCESS;

            result = pesec_parser_parse_expression(parser, ast, &condition_node_id, PESEC_BINDING_POWER_NONE);
            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            result = pesec_parser_parse_expression(parser, ast, &loop_body_node_id, PESEC_BINDING_POWER_NONE);
            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            *node_id = pesec_while_node_new(ast, condition_node_id, loop_body_node_id);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_DEBUG_LOG:
        {
            pesec_parser_advance(parser);
            pesec_node_id_t value_node_id = PESEC_NODE_ID_INVALID;

            const pesec_parser_result_t result = pesec_parser_parse_expression(
                parser, ast, &value_node_id, PESEC_BINDING_POWER_NONE
            );
            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            *node_id = pesec_debug_log_node_new(ast, value_node_id);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        case PESEC_TOKEN_KIND_KEYWORD_FN:
        {
            pesec_parser_advance(parser);
            pesec_node_id_t body_node_id;

            const pesec_parser_result_t result = pesec_parser_parse_expression(
                parser, ast, &body_node_id, PESEC_BINDING_POWER_NONE
            );
            if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

            *node_id = pesec_function_node_new(ast, body_node_id);
            return PESEC_PARSER_RESULT_SUCCESS;
        }
        default:
            *node_id = PESEC_NODE_ID_INVALID;
            return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;
    }
}

static pesec_parser_result_t pesec_parser_parse_postfix(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
)
{
    for (;;)
    {
        switch (parser->current.kind)
        {
            case PESEC_TOKEN_KIND_EQUAL:
            {
                const pesec_node_id_t target = *node_id;
                pesec_parser_advance(parser);

                pesec_node_id_t value_node_id;
                const pesec_parser_result_t result = pesec_parser_parse_expression(
                    parser, ast,
                    &value_node_id,
                    PESEC_BINDING_POWER_NONE
                );
                if (result != PESEC_PARSER_RESULT_SUCCESS) return result;

                *node_id = pesec_assignment_node_new(ast, target, value_node_id);
                break;
            }

            case PESEC_TOKEN_KIND_PAREN_LEFT:
            {
                const pesec_node_id_t callee = *node_id;
                pesec_parser_advance(parser);

                if (!pesec_parser_match(parser, PESEC_TOKEN_KIND_PAREN_RIGHT))
                    return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;

                pesec_parser_advance(parser);

                *node_id = pesec_call_node_new(ast, callee);
                break;
            }
            default:
                return PESEC_PARSER_RESULT_SUCCESS;
        }
    }

    return PESEC_PARSER_RESULT_SUCCESS;
}

static pesec_parser_result_t pesec_parser_parse_block(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id,
    const pesec_token_kind_t terminator_kind
)
{
    if (pesec_parser_match(parser, terminator_kind))
    {
        *node_id = PESEC_NODE_ID_INVALID;
        return PESEC_PARSER_RESULT_SUCCESS;
    }

    pesec_node_id_t buffer[PESEC_BLOCK_NODE_CAPACITY];
    pesec_node_id_t* statements = buffer;

    size_t capacity = PESEC_BLOCK_NODE_CAPACITY;
    size_t count = 0;

    bool allocated = false;

    while (!pesec_parser_match(parser, terminator_kind))
    {
        if (count >= capacity)
        {
            const size_t new_capacity = capacity << 1;

            if (!allocated)
            {
                statements = (pesec_node_id_t*)malloc(new_capacity * sizeof(pesec_node_id_t));
                if (statements == nullptr)
                {
                    *node_id = PESEC_NODE_ID_INVALID;
                    return PESEC_PARSER_RESULT_AST_ERROR;
                }
                memcpy(statements, buffer, count * sizeof(pesec_node_id_t));
                allocated = true;
            } else
            {
                const auto new_statements = (pesec_node_id_t*)realloc(
                    statements,
                    new_capacity * sizeof(pesec_node_id_t)
                );
                if (new_statements == nullptr)
                {
                    free(statements);
                    *node_id = PESEC_NODE_ID_INVALID;
                    return PESEC_PARSER_RESULT_AST_ERROR;
                }
                statements = new_statements;
            }

            capacity = new_capacity;
        }

        pesec_node_id_t head = PESEC_NODE_ID_INVALID;
        const pesec_parser_result_t result = pesec_parser_parse_expression(
            parser, ast, &head, PESEC_BINDING_POWER_NONE
        );

        if (result != PESEC_PARSER_RESULT_SUCCESS)
        {
            if (allocated) free(statements);
            *node_id = PESEC_NODE_ID_INVALID;
            return result;
        }

        statements[count] = head;
        count += 1;

        if (!pesec_parser_match(parser, PESEC_TOKEN_KIND_SEMICOLON))
        {
            if (allocated) free(statements);
            *node_id = PESEC_NODE_ID_INVALID;
            return PESEC_PARSER_RESULT_UNEXPECTED_TOKEN;
        }

        pesec_parser_advance(parser);
    }

    *node_id = pesec_block_node_new(ast, statements, count);

    if (allocated) free(statements);

    return *node_id == PESEC_NODE_ID_INVALID
               ? PESEC_PARSER_RESULT_AST_ERROR
               : PESEC_PARSER_RESULT_SUCCESS;
}
