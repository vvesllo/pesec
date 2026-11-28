#include "include/runtime/environment.h"


pesec_environment_t pesec_environment_new()
{
    return (pesec_environment_t){
        .items = {},
        .capacity = PESEC_ENVIRONMENT_CAPACITY,
        .size = 0
    };
}

bool pesec_environment_push_variable(
    pesec_environment_t* restrict environment,
    const pesec_variable_t variable
)
{
    // todo: hashing
    if (environment->size >= environment->capacity) return false;

    environment->items[environment->size].as.variable = variable;
    environment->items[environment->size].kind = PESEC_ENVIRONMENT_ENTRY_KIND_VARIABLE;

    environment->size += 1;

    return true;
}

bool pesec_environment_set_variable(
    pesec_environment_t* restrict environment,
    const pesec_string_view_t name,
    const pesec_value_t value
)
{
    for (size_t i = 0; i < environment->size; ++i)
    {
        pesec_environment_entry_t* item = &environment->items[i];
        if (item->kind != PESEC_ENVIRONMENT_ENTRY_KIND_VARIABLE) continue;

        if (pesec_string_view_equals(item->as.variable.name, name))
        {
            if (!pesec_variable_assign_value(&item->as.variable, value)) return false;
            return true;
        }
    }

    return false;
}

const pesec_environment_entry_t* pesec_environment_get(
    const pesec_environment_t* restrict environment,
    const pesec_string_view_t name
)
{
    for (size_t i = 0; i < environment->size; ++i)
    {
        const pesec_environment_entry_t* item = &environment->items[i];

        if (item->kind == PESEC_ENVIRONMENT_ENTRY_KIND_VARIABLE &&
            pesec_string_view_equals(item->as.variable.name, name))
            return item;
    }

    return nullptr;
}
