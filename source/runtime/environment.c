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

    environment->items[environment->size].variable = variable;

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

        if (pesec_string_view_equals(item->variable.name, name))
        {
            item->variable.value = value;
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

        if (pesec_string_view_equals(item->variable.name, name))
            return item;
    }

    return nullptr;
}
