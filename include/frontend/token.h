#ifndef PESEC_TOKEN_H
#define PESEC_TOKEN_H

#include "include/common/string_view.h"

typedef enum pesec_token_kind
{
    PESEC_TOKEN_KIND_EOF = 0,
    PESEC_TOKEN_KIND_NUMBER,
    PESEC_TOKEN_KIND_STRING,
    PESEC_TOKEN_KIND_IDENTIFIER,

    PESEC_TOKEN_KIND_KEYWORD_NONE,
    PESEC_TOKEN_KIND_KEYWORD_TRUE,
    PESEC_TOKEN_KIND_KEYWORD_FALSE,

    PESEC_TOKEN_KIND_KEYWORD_LET,
    PESEC_TOKEN_KIND_KEYWORD_IF,
    PESEC_TOKEN_KIND_KEYWORD_ELSE,
    PESEC_TOKEN_KIND_KEYWORD_WHILE,
    PESEC_TOKEN_KIND_KEYWORD_FN,
    PESEC_TOKEN_KIND_KEYWORD_DEBUG_LOG,

    PESEC_TOKEN_KIND_PLUS,
    PESEC_TOKEN_KIND_MINUS,
    PESEC_TOKEN_KIND_ASTERISK,
    PESEC_TOKEN_KIND_SLASH,

    PESEC_TOKEN_KIND_EQUAL,

    PESEC_TOKEN_KIND_COLON,
    PESEC_TOKEN_KIND_SEMICOLON,

    PESEC_TOKEN_KIND_PAREN_LEFT,
    PESEC_TOKEN_KIND_PAREN_RIGHT,
    PESEC_TOKEN_KIND_BRACE_LEFT,
    PESEC_TOKEN_KIND_BRACE_RIGHT,
    PESEC_TOKEN_KIND_BRACKET_LEFT,
    PESEC_TOKEN_KIND_BRACKET_RIGHT,
} pesec_token_kind_t;

typedef union pesec_token_data
{
    double number;
    pesec_string_view_t string_view;
} pesec_token_data_t;

typedef struct pesec_token
{
    pesec_token_kind_t kind;
    pesec_token_data_t data;
} pesec_token_t;

pesec_token_t pesec_token_new(pesec_token_kind_t kind, pesec_token_data_t data);

pesec_token_t pesec_token_blank(pesec_token_kind_t kind);

size_t pesec_token_to_cstr(const pesec_token_t* restrict token, char* restrict buffer, size_t size);

#endif // PESEC_TOKEN_H
