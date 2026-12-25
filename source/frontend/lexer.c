#include "include/frontend/lexer.h"

#include <ctype.h>

pesec_lexer_t pesec_lexer_new(const char* restrict source, const size_t size)
{
    return (pesec_lexer_t){
        .source = source,
        .i = 0,
        .size = size,
    };
}

void pesec_lexer_destroy(const pesec_lexer_t* restrict lexer)
{
    (void)lexer;
}

static bool pesec_lexer_can_advance(const pesec_lexer_t* restrict lexer)
{
    return lexer->i < lexer->size;
}

static void pesec_lexer_advance(pesec_lexer_t* restrict lexer)
{
    lexer->i += 1;
}

static char pesec_lexer_peek(const pesec_lexer_t* restrict lexer)
{
    if (lexer->i >= lexer->size) return '\0';
    return lexer->source[lexer->i];
}

static pesec_lexer_result_t pesec_lexer_next_identifier(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token);

static pesec_lexer_result_t pesec_lexer_next_number(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token);

static pesec_lexer_result_t pesec_lexer_next_string(
    pesec_lexer_t* restrict lexer,
    pesec_token_t* restrict token,
    unsigned char quote
);

static pesec_lexer_result_t pesec_lexer_next_operator(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token);

pesec_lexer_result_t pesec_lexer_next(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token)
{
    while (pesec_lexer_can_advance(lexer))
    {
        if (!isspace(pesec_lexer_peek(lexer)))
            break;
        pesec_lexer_advance(lexer);
    }

    if (!pesec_lexer_can_advance(lexer))
    {
        *token = pesec_token_blank(PESEC_TOKEN_KIND_EOF);
        return PESEC_LEXER_RESULT_EOF_REACHED;
    }

    const unsigned char current = pesec_lexer_peek(lexer);

    if (isalpha(current) || current == '_') return pesec_lexer_next_identifier(lexer, token);
    if (isdigit(current)) return pesec_lexer_next_number(lexer, token);
    if (current == '"' || current == '`') return pesec_lexer_next_string(lexer, token, current);

    return pesec_lexer_next_operator(lexer, token);
}

static pesec_lexer_result_t pesec_lexer_next_identifier(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token)
{
    size_t size = 0;
    const char* begin = lexer->source + lexer->i;

    unsigned char current = pesec_lexer_peek(lexer);

    while ((isalnum(current) || current == '_') && pesec_lexer_can_advance(lexer))
    {
        size += 1;
        pesec_lexer_advance(lexer);
        current = pesec_lexer_peek(lexer);
    }

    const pesec_string_view_t string_view = pesec_string_view_new(begin, size);

    pesec_token_kind_t kind = PESEC_TOKEN_KIND_IDENTIFIER;

    if (pesec_string_view_equals_cstr(string_view, "none")) kind = PESEC_TOKEN_KIND_KEYWORD_NONE;
    else if (pesec_string_view_equals_cstr(string_view, "true")) kind = PESEC_TOKEN_KIND_KEYWORD_TRUE;
    else if (pesec_string_view_equals_cstr(string_view, "false")) kind = PESEC_TOKEN_KIND_KEYWORD_FALSE;
    else if (pesec_string_view_equals_cstr(string_view, "let")) kind = PESEC_TOKEN_KIND_KEYWORD_LET;
    else if (pesec_string_view_equals_cstr(string_view, "if")) kind = PESEC_TOKEN_KIND_KEYWORD_IF;
    else if (pesec_string_view_equals_cstr(string_view, "else")) kind = PESEC_TOKEN_KIND_KEYWORD_ELSE;
    else if (pesec_string_view_equals_cstr(string_view, "while")) kind = PESEC_TOKEN_KIND_KEYWORD_WHILE;
    else if (pesec_string_view_equals_cstr(string_view, "fn")) kind = PESEC_TOKEN_KIND_KEYWORD_FN;
    else if (pesec_string_view_equals_cstr(string_view, "debug_log")) kind = PESEC_TOKEN_KIND_KEYWORD_DEBUG_LOG;

    *token = (pesec_token_t){
        .kind = kind,
        .data.string_view = string_view
    };

    return PESEC_LEXER_RESULT_SUCCESS;
}

static pesec_lexer_result_t pesec_lexer_next_number(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token)
{
    double number = 0;
    unsigned char current = pesec_lexer_peek(lexer);

    while (isdigit(current) && pesec_lexer_can_advance(lexer))
    {
        number = number * 10 + current - '0';
        pesec_lexer_advance(lexer);
        current = pesec_lexer_peek(lexer);
    }

    *token = (pesec_token_t){
        .kind = PESEC_TOKEN_KIND_NUMBER,
        .data.number = number,
    };

    return PESEC_LEXER_RESULT_SUCCESS;
}

static pesec_lexer_result_t pesec_lexer_next_string(
    pesec_lexer_t* restrict lexer,
    pesec_token_t* restrict token,
    const unsigned char quote
)
{
    pesec_lexer_advance(lexer);

    size_t size = 0;
    const char* begin = lexer->source + lexer->i;
    unsigned char current = pesec_lexer_peek(lexer);

    while (current != quote && pesec_lexer_can_advance(lexer))
    {
        size += 1;
        pesec_lexer_advance(lexer);
        current = pesec_lexer_peek(lexer);
    }
    if (!pesec_lexer_can_advance(lexer))
        return PESEC_LEXER_RESULT_UNCLOSED_STRING;

    pesec_lexer_advance(lexer);

    *token = (pesec_token_t){
        .kind = PESEC_TOKEN_KIND_STRING,
        .data.string_view = pesec_string_view_new(begin, size)
    };

    return PESEC_LEXER_RESULT_SUCCESS;
}

static pesec_lexer_result_t pesec_lexer_next_with(
    pesec_lexer_t* restrict lexer,
    pesec_token_t* restrict token,
    const pesec_token_kind_t token_kind
)
{
    *token = pesec_token_blank(token_kind);
    pesec_lexer_advance(lexer);
    return PESEC_LEXER_RESULT_SUCCESS;
}

static pesec_lexer_result_t pesec_lexer_next_operator(pesec_lexer_t* restrict lexer, pesec_token_t* restrict token)
{
    const unsigned char current = pesec_lexer_peek(lexer);
    switch (current)
    {
        case '+': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_PLUS);
        case '-': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_MINUS);
        case '*': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_ASTERISK);
        case '/': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_SLASH);
        case '=': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_EQUAL);
        case ':': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_COLON);
        case ';': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_SEMICOLON);
        case '(': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_PAREN_LEFT);
        case ')': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_PAREN_RIGHT);
        case '{': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_BRACE_LEFT);
        case '}': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_BRACE_RIGHT);
        case '[': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_BRACKET_LEFT);
        case ']': return pesec_lexer_next_with(lexer, token, PESEC_TOKEN_KIND_BRACKET_RIGHT);
        default:
            return PESEC_LEXER_RESULT_UNKNOWN_CHARACTER;
    }
}
