#ifndef PESEC_PARSER_H
#define PESEC_PARSER_H

#include "lexer.h"
#include "include/ast/types.h"

typedef enum pesec_parser_result: char
{
    PESEC_PARSER_RESULT_SUCCESS = 0,
    PESEC_PARSER_RESULT_UNEXPECTED_TOKEN,
    PESEC_PARSER_RESULT_AST_ERROR,
    PESEC_PARSER_RESULT_AST_INVALID_NODE_ID,
} pesec_parser_result_t;

typedef struct pesec_parser
{
    pesec_lexer_t* lexer;
    pesec_token_t current;
} pesec_parser_t;

const char* pesec_parser_result_as_cstr(pesec_parser_result_t result);

pesec_parser_t pesec_parser_new(pesec_lexer_t* restrict lexer);

void pesec_parser_destroy(const pesec_parser_t* restrict parser);

pesec_parser_result_t pesec_parser_parse(
    pesec_parser_t* restrict parser,
    pesec_ast_t* restrict ast,
    pesec_node_id_t* restrict node_id
);

#endif // PESEC_PARSER_H
