#ifndef PESEC_ENVIRONMENT_H
#define PESEC_ENVIRONMENT_H

#include "value.h"
#include "variable.h"
#include "scope.h"
#include "include/common/string_view.h"

static constexpr size_t PESEC_ENVIRONMENT_CAPACITY = 64;

typedef struct pesec_environment
{
    pesec_scope_t scopes[PESEC_ENVIRONMENT_CAPACITY];
    size_t capacity;
    size_t size;
} pesec_environment_t;

pesec_environment_t pesec_environment_new();

void pesec_environment_destroy(pesec_environment_t* restrict environment);

bool pesec_environment_push_scope(pesec_environment_t* restrict environment);

bool pesec_environment_pop_scope(pesec_environment_t* restrict environment);

bool pesec_environment_push_variable(
    pesec_environment_t* restrict environment,
    pesec_variable_t variable
);

bool pesec_environment_set_variable(
    pesec_environment_t* restrict environment,
    pesec_string_view_t name,
    pesec_value_t value
);

bool pesec_environment_get(
    const pesec_environment_t* restrict environment,
    pesec_string_view_t name,
    pesec_value_t* restrict out
);

#endif // PESEC_ENVIRONMENT_H
