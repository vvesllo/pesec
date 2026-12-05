#include "include/runtime/scope.h"

#include <string.h>


static size_t pesec_scope_index_from_hash(const size_t hash, const size_t capacity)
{
    return hash % capacity;
}

// FNV-1a hashing
static size_t pesec_scope_hash(const pesec_string_view_t key)
{
    size_t hash = 2166136261u;

    for (size_t i = 0; i < key.size; i++)
    {
        hash ^= (unsigned char)key.data[i];
        hash *= 16777619u;
    }

    return hash;
}

pesec_scope_t pesec_scope_new()
{
    return (pesec_scope_t){
        .items = {},
        .occupied = {},
        .capacity = PESEC_SCOPE_CAPACITY,
        .size = 0,
    };
}

void pesec_scope_destroy(pesec_scope_t* restrict scope)
{
    pesec_scope_reset(scope);
    // clear allocated memory
}

void pesec_scope_reset(pesec_scope_t* restrict scope)
{
    memset(scope->occupied, false, scope->capacity * sizeof(scope->occupied[0]));
    scope->capacity = PESEC_SCOPE_CAPACITY;
    scope->size = 0;
}

bool pesec_scope_push(pesec_scope_t* restrict scope, const pesec_variable_t variable)
{
    if (scope->size >= scope->capacity) return false;

    const size_t hash = pesec_scope_hash(variable.name);

    for (size_t probe = 0; probe < scope->capacity; probe++)
    {
        const size_t index = pesec_scope_index_from_hash(hash + probe, scope->capacity);
        if (scope->occupied[index])
        {
            if (pesec_string_view_equals(scope->items[index].name, variable.name))
                return false;

            continue;
        }

        scope->occupied[index] = true;
        scope->items[index] = variable;
        scope->size += 1;

        return true;
    }

    return false;
}

bool pesec_scope_set(pesec_scope_t* restrict scope, const pesec_string_view_t name, const pesec_value_t value)
{
    const size_t hash = pesec_scope_hash(name);

    for (size_t probe = 0; probe < scope->capacity; probe++)
    {
        const size_t index = pesec_scope_index_from_hash(hash + probe, scope->capacity);
        pesec_variable_t* item = &scope->items[index];

        if (scope->occupied[index] && pesec_string_view_equals(item->name, name))
        {
            item->value = value;
            return true;
        }
    }

    return false;
}

bool pesec_scope_get(const pesec_scope_t* restrict scope, const pesec_string_view_t name, pesec_value_t* restrict out)
{
    const size_t hash = pesec_scope_hash(name);

    for (size_t probe = 0; probe < scope->capacity; probe++)
    {
        const size_t index = pesec_scope_index_from_hash(hash + probe, scope->capacity);
        const pesec_variable_t* item = &scope->items[index];

        if (scope->occupied[index] && pesec_string_view_equals(item->name, name))
        {
            *out = item->value;
            return true;
        }
    }

    return false;
}
