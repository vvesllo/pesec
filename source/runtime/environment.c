#include "include/runtime/environment.h"


pesec_environment_t pesec_environment_new()
{
    return (pesec_environment_t){
        .items = {},
        .capacity = PESEC_ENVIRONMENT_CAPACITY,
        .size = 0
    };
}

bool pesec_environment_push(
    pesec_environment_t* restrict environment,
    const pesec_string_view_t name,
    const pesec_environment_kind_t kind,
    const pesec_environment_data_t data
)
{
    // todo: hashing
    if (environment->size >= environment->capacity) return false;

    environment->items[environment->size].name = name;
    environment->items[environment->size].kind = kind;
    environment->items[environment->size].data = data;

    environment->size += 1;

    return true;
}

bool pesec_environment_set(
    pesec_environment_t* restrict environment,
    const pesec_string_view_t name,
    const pesec_environment_kind_t kind,
    const pesec_environment_data_t data
)
{
    (void)kind;
    for (size_t i = 0; i < environment->size; ++i)
    {
        if (pesec_string_view_equals(environment->items[i].name, name) &&
            environment->items[i].kind == kind)
        {
            environment->items[i].data = data;
            return true;
        }
    }

    return false;
}

const pesec_environment_entry_t* pesec_environment_get(
    const pesec_environment_t* restrict environment,
    const pesec_environment_kind_t kind,
    const pesec_string_view_t name
)
{
    for (size_t i = 0; i < environment->size; ++i)
    {
        if (pesec_string_view_equals(environment->items[i].name, name) &&
            environment->items[i].kind == kind)
        {
            return &environment->items[i];
        }
    }

    return nullptr;
}
