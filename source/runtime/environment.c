#include "include/runtime/environment.h"

#include "include/ast/types.h"


pesec_environment_t pesec_environment_new()
{
    return (pesec_environment_t){
        .scopes = {},
        .capacity = PESEC_ENVIRONMENT_CAPACITY,
        .size = 0
    };
}

void pesec_environment_destroy(pesec_environment_t* restrict environment)
{
    for (size_t i = 0; i < environment->size; i++)
    {
        pesec_scope_destroy(&environment->scopes[i]);
    }

    environment->size = 0;
    environment->capacity = PESEC_ENVIRONMENT_CAPACITY;
}

bool pesec_environment_push_scope(pesec_environment_t* restrict environment)
{
    if (environment->size + 1 >= environment->capacity) return false;

    environment->scopes[environment->size] = pesec_scope_new();
    environment->size += 1;

    return true;
}

bool pesec_environment_pop_scope(pesec_environment_t* restrict environment)
{
    if (environment->size == 0) return false;

    pesec_scope_reset(&environment->scopes[environment->size - 1]);
    environment->size -= 1;

    return true;
}

bool pesec_environment_push_variable(
    pesec_environment_t* restrict environment,
    const pesec_variable_t variable
)
{
    if (environment->size == 0) return false;
    return pesec_scope_push(&environment->scopes[environment->size - 1], variable);
}

bool pesec_environment_set_variable(
    pesec_environment_t* restrict environment,
    const pesec_string_view_t name,
    const pesec_value_t value
)
{
    if (environment->size == 0) return false;

    for (size_t i = 0; i < environment->size; i++)
    {
        if (pesec_scope_set(&environment->scopes[environment->size - i - 1], name, value))
            return true;
    }

    return false;
}

bool pesec_environment_get(
    const pesec_environment_t* restrict environment,
    const pesec_string_view_t name,
    pesec_value_t* restrict out
)
{
    if (environment->size == 0) return false;

    for (size_t i = 0; i < environment->size; i++)
    {
        if (pesec_scope_get(&environment->scopes[environment->size - i - 1], name, out))
            return true;
    }

    return false;
}
