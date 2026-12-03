#ifndef PESEC_VALUE_H
#define PESEC_VALUE_H

#include <stddef.h>

typedef enum pesec_value_kind : char
{
    PESEC_VALUE_KIND_NONE,
    PESEC_VALUE_KIND_NUMBER,
    PESEC_VALUE_KIND_BOOL,
} pesec_value_kind_t;

typedef union pesec_value_data
{
    double number;
    bool boolean;
} pesec_value_data_t;

typedef struct pesec_value
{
    pesec_value_kind_t kind;
    pesec_value_data_t data;
} pesec_value_t;

pesec_value_t pesec_value_new_number(double number);

pesec_value_t pesec_value_new_bool(bool boolean);

pesec_value_t pesec_value_new_none();

bool pesec_value_get_bool(const pesec_value_t* restrict value);

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict buffer, size_t size);

#endif // PESEC_VALUE_H
