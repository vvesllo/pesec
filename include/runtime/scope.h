#ifndef PESEC_SCOPE_H
#define PESEC_SCOPE_H

#include "include/common/string_view.h"
#include "include/runtime/variable.h"

static constexpr size_t PESEC_SCOPE_CAPACITY = 64;

typedef struct pesec_scope
{
    bool occupied[PESEC_SCOPE_CAPACITY];
    pesec_variable_t items[PESEC_SCOPE_CAPACITY];
    size_t capacity;
    size_t size;
} pesec_scope_t;

pesec_scope_t pesec_scope_new();

void pesec_scope_destroy(pesec_scope_t* restrict scope);

void pesec_scope_reset(pesec_scope_t* restrict scope);

bool pesec_scope_push(pesec_scope_t* restrict scope, pesec_variable_t variable);

bool pesec_scope_set(pesec_scope_t* restrict scope, pesec_string_view_t name, pesec_value_t value);

bool pesec_scope_get(const pesec_scope_t* restrict scope, pesec_string_view_t name, pesec_value_t* restrict out);

#endif // PESEC_SCOPE_H
