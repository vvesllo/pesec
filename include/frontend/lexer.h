#ifndef PESEC_LEXER_H
#define PESEC_LEXER_H

#include "include/frontend/token.h"

typedef enum pesec_lexer_result: char
{
    PESEC_LEXER_RESULT_SUCCESS = 0,
    PESEC_LEXER_RESULT_EOF_REACHED,
    PESEC_LEXER_RESULT_UNKNOWN_CHARACTER,
    PESEC_LEXER_RESULT_UNCLOSED_STRING,
} pesec_lexer_result_t;

typedef struct pesec_lexer
{
    const char* source;
    size_t i;
    size_t size;
} pesec_lexer_t;

pesec_lexer_t pesec_lexer_new(const char* restrict source, size_t size);

void pesec_lexer_destroy(const pesec_lexer_t* restrict lexer);

pesec_lexer_result_t pesec_lexer_next(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token);

#endif // PESEC_LEXER_H
