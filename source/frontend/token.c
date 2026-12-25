#include "include/frontend/token.h"

#include <stdio.h>

pesec_token_t pesec_token_new(const pesec_token_kind_t kind, const pesec_token_data_t data)
{
    return (pesec_token_t){
        .kind = kind,
        .data = data,
    };
}

pesec_token_t pesec_token_blank(const pesec_token_kind_t kind)
{
    return pesec_token_new(kind, (pesec_token_data_t){0});
}

size_t pesec_token_to_cstr(const pesec_token_t* restrict token, char* restrict buffer, const size_t size)
{
    switch (token->kind)
    {
        case PESEC_TOKEN_KIND_EOF: return snprintf(buffer, size, "[unknown]");
        case PESEC_TOKEN_KIND_NUMBER: return snprintf(buffer, size, "[number=%g]", token->data.number);
        case PESEC_TOKEN_KIND_STRING:
            return snprintf(buffer, size, "[string='%" PESEC_SV_FMT "']", PESEC_SV_ARG(token->data.string_view));
        case PESEC_TOKEN_KIND_IDENTIFIER:
            return snprintf(buffer, size, "[identifier=%" PESEC_SV_FMT "]", PESEC_SV_ARG(token->data.string_view));

        case PESEC_TOKEN_KIND_KEYWORD_NONE: return snprintf(buffer, size, "[keyword=none]");
        case PESEC_TOKEN_KIND_KEYWORD_TRUE: return snprintf(buffer, size, "[keyword=true]");
        case PESEC_TOKEN_KIND_KEYWORD_FALSE: return snprintf(buffer, size, "[keyword=false]");

        case PESEC_TOKEN_KIND_KEYWORD_LET: return snprintf(buffer, size, "[keyword=let]");
        case PESEC_TOKEN_KIND_KEYWORD_IF: return snprintf(buffer, size, "[keyword=if]");
        case PESEC_TOKEN_KIND_KEYWORD_ELSE: return snprintf(buffer, size, "[keyword=else]");
        case PESEC_TOKEN_KIND_KEYWORD_WHILE: return snprintf(buffer, size, "[keyword=while]");
        case PESEC_TOKEN_KIND_KEYWORD_FN: return snprintf(buffer, size, "[keyword=fn]");
        case PESEC_TOKEN_KIND_KEYWORD_DEBUG_LOG: return snprintf(buffer, size, "[keyword=debug_log]");

        case PESEC_TOKEN_KIND_PLUS: return snprintf(buffer, size, "[plus]");
        case PESEC_TOKEN_KIND_MINUS: return snprintf(buffer, size, "[minus]");
        case PESEC_TOKEN_KIND_ASTERISK: return snprintf(buffer, size, "[asterisk]");
        case PESEC_TOKEN_KIND_SLASH: return snprintf(buffer, size, "[slash]");

        case PESEC_TOKEN_KIND_EQUAL: return snprintf(buffer, size, "[equal]");

        case PESEC_TOKEN_KIND_COLON: return snprintf(buffer, size, "[colon]");
        case PESEC_TOKEN_KIND_SEMICOLON: return snprintf(buffer, size, "[semi-colon]");

        case PESEC_TOKEN_KIND_PAREN_LEFT: return snprintf(buffer, size, "[paren-left]");
        case PESEC_TOKEN_KIND_PAREN_RIGHT: return snprintf(buffer, size, "[paren-right]");
        case PESEC_TOKEN_KIND_BRACE_LEFT: return snprintf(buffer, size, "[brace-left]");
        case PESEC_TOKEN_KIND_BRACE_RIGHT: return snprintf(buffer, size, "[brace-right]");
        case PESEC_TOKEN_KIND_BRACKET_LEFT: return snprintf(buffer, size, "[bracket-left]");
        case PESEC_TOKEN_KIND_BRACKET_RIGHT: return snprintf(buffer, size, "[bracket-right]");
    }

    return 0;
}
