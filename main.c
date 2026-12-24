#include <stdio.h>
#include <stdlib.h>

#include "include/ast/ast.h"
#include "include/common/log.h"
#include "include/frontend/lexer.h"
#include "include/frontend/parser.h"

[[maybe_unused]] static void print_value(const pesec_value_t* restrict value)
{
    constexpr size_t PESEC_VALUE_BUFFER_MAX_CAPACITY = 128;
    char buffer[PESEC_VALUE_BUFFER_MAX_CAPACITY];

    pesec_value_to_cstr(value, buffer, PESEC_VALUE_BUFFER_MAX_CAPACITY);

    pesec_log("%s", buffer);
}

[[maybe_unused]] static void print_token(const pesec_token_t* restrict token)
{
    constexpr size_t PESEC_TOKEN_BUFFER_MAX_CAPACITY = 128;
    char buffer[PESEC_TOKEN_BUFFER_MAX_CAPACITY];

    pesec_token_to_cstr(token, buffer, PESEC_TOKEN_BUFFER_MAX_CAPACITY);

    pesec_log("%s", buffer);
}

int main()
{
    const auto filename = "../examples/main.pesec";
    FILE* file = fopen(filename, "rb");

    if (!file)
    {
        pesec_log("failed to open input file `%s`", filename);
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    const size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    const auto source = (char*)malloc((size + 1) * sizeof(char));

    if (!source)
    {
        fclose(file);
        pesec_log("failed to allocate memory");
        return EXIT_FAILURE;
    }

    fread(source, sizeof(char), size, file);
    source[size] = '\0';

    fclose(file);

    pesec_lexer_t lexer = pesec_lexer_new(source, size);
    pesec_parser_t parser = pesec_parser_new(&lexer);
    pesec_ast_t ast = pesec_ast_new();
    pesec_environment_t global_environment = pesec_environment_new();
    pesec_value_t value = pesec_value_new_none();

    pesec_environment_push_scope(&global_environment);

    pesec_node_id_t root = PESEC_NODE_ID_INVALID;
    const pesec_parser_result_t parser_result = pesec_parser_parse(&parser, &ast, &root);

    if (parser_result != PESEC_PARSER_RESULT_SUCCESS)
    {
        pesec_environment_destroy(&global_environment);
        pesec_value_decrease_ref(&value);
        pesec_ast_destroy(&ast);
        pesec_parser_destroy(&parser);
        pesec_lexer_destroy(&lexer);
        free(source);

        pesec_log("parsing error: %d (%s)", parser_result, pesec_parser_result_as_cstr(parser_result));
        return EXIT_FAILURE;
    }

    const pesec_ast_result_t ast_result = pesec_ast_evaluate(&ast, root, &global_environment, &value);

    if (ast_result != PESEC_AST_RESULT_SUCCESS)
    {
        pesec_environment_destroy(&global_environment);
        pesec_value_decrease_ref(&value);
        pesec_ast_destroy(&ast);
        pesec_parser_destroy(&parser);
        pesec_lexer_destroy(&lexer);
        free(source);

        pesec_log("ast evaluating error: %d (%s)", ast_result, pesec_ast_result_as_cstr(ast_result));
        return EXIT_FAILURE;
    }

    print_value(&value);

    pesec_environment_destroy(&global_environment);
    pesec_value_decrease_ref(&value);
    pesec_ast_destroy(&ast);
    pesec_parser_destroy(&parser);
    pesec_lexer_destroy(&lexer);
    free(source);

    return EXIT_SUCCESS;
}
