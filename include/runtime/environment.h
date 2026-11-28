#ifndef PESEC_ENVIRONMENT_H
#define PESEC_ENVIRONMENT_H

#include "value.h"
#include "variable.h"
#include "include/common/string_view.h"

static constexpr size_t PESEC_ENVIRONMENT_CAPACITY = 64;

typedef enum pesec_environment_entry_kind : char
{
    PESEC_ENVIRONMENT_ENTRY_KIND_VARIABLE,
    PESEC_ENVIRONMENT_ENTRY_KIND_TYPE,
} pesec_environment_entry_kind_t;

typedef struct pesec_environment_entry
{
    pesec_environment_entry_kind_t kind;
    union
    {
        pesec_variable_t variable;
    } as;
} pesec_environment_entry_t;

typedef struct pesec_environment pesec_environment_t;

typedef struct pesec_environment
{
    pesec_environment_entry_t items[PESEC_ENVIRONMENT_CAPACITY];
    size_t capacity;
    size_t size;
} pesec_environment_t;

pesec_environment_t pesec_environment_new();

bool pesec_environment_push_variable(
    pesec_environment_t* restrict environment,
    pesec_variable_t variable
);

bool pesec_environment_set_variable(
    pesec_environment_t* restrict environment,
    pesec_string_view_t name,
    pesec_value_t value
);

const pesec_environment_entry_t* pesec_environment_get(
    const pesec_environment_t* restrict environment,
    pesec_string_view_t name
);

#endif // PESEC_ENVIRONMENT_H
