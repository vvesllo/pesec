#include "include/runtime/scope.h"

#include "include/common/log.h"

pesec_scope_t pesec_scope_new()
{
    return (pesec_scope_t){
        .items = {},
        .capacity = PESEC_SCOPE_CAPACITY,
        .size = 0,
    };
}

void pesec_scope_reset(pesec_scope_t* restrict scope)
{
    scope->capacity = PESEC_SCOPE_CAPACITY;
    scope->size = 0;
}

bool pesec_scope_push(pesec_scope_t* restrict scope, const pesec_variable_t variable)
{
    // todo: hashing
    if (scope->size >= scope->capacity) return false;

    for (size_t i = 0; i < scope->size; i++)
    {
        if (pesec_string_view_equals(scope->items[i].name, variable.name))
        {
            return false;
        }
    }

    scope->items[scope->size] = variable;
    scope->size += 1;

    return true;
}

bool pesec_scope_set(pesec_scope_t* restrict scope, const pesec_string_view_t name, pesec_value_t value)
{
    for (size_t i = 0; i < scope->size; i++)
    {
        pesec_variable_t* item = &scope->items[i];

        if (pesec_string_view_equals(item->name, name))
        {
            item->value = value;
            return true;
        }
    }

    return false;
}

bool pesec_scope_get(const pesec_scope_t* restrict scope, const pesec_string_view_t name, pesec_value_t* restrict out)
{
    for (size_t i = 0; i < scope->size; i++)
    {
        const pesec_variable_t* item = &scope->items[i];

        if (pesec_string_view_equals(item->name, name))
        {
            *out = item->value;
            return true;
        }
    }

    return false;
}
