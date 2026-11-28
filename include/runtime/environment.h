#ifndef PESEC_ENVIRONMENT_H
#define PESEC_ENVIRONMENT_H

#include "value.h"
#include "include/common/string_view.h"

constexpr size_t PESEC_ENVIRONMENT_CAPACITY = 64;

typedef enum pesec_environment_kind : char
{
    PESEC_ENVIRONMENT_KIND_VARIABLE,
    PESEC_ENVIRONMENT_KIND_TYPE,
} pesec_environment_kind_t;

typedef union pesec_environment_data
{
    pesec_value_t value;
    // "pesec_type_t" or mb "pesec_node_id_t" idk
} pesec_environment_data_t;

typedef struct pesec_environment_entry
{
    pesec_string_view_t name;
    pesec_environment_kind_t kind;
    pesec_environment_data_t data;
} pesec_environment_entry_t;

typedef struct pesec_environment pesec_environment_t;

typedef struct pesec_environment
{
    pesec_environment_entry_t items[PESEC_ENVIRONMENT_CAPACITY];
    size_t capacity;
    size_t size;
} pesec_environment_t;

pesec_environment_t pesec_environment_new();

bool pesec_environment_push(
    pesec_environment_t* restrict environment,
    pesec_string_view_t name,
    pesec_environment_kind_t kind,
    pesec_environment_data_t data
);

bool pesec_environment_set(
    pesec_environment_t* restrict environment,
    pesec_string_view_t name,
    pesec_environment_kind_t kind,
    pesec_environment_data_t data
);

const pesec_environment_entry_t* pesec_environment_get(
    const pesec_environment_t* restrict environment,
    pesec_environment_kind_t kind,
    pesec_string_view_t name
);

#endif // PESEC_ENVIRONMENT_H
