#ifndef PESEC_VALUE_H
#define PESEC_VALUE_H

#include <stdint.h>
#include <stddef.h>

typedef enum pesec_value_kind : char
{
    PESEC_VALUE_KIND_NONE,
    PESEC_VALUE_KIND_FLOATING,
    PESEC_VALUE_KIND_INTEGER,
    PESEC_VALUE_KIND_BOOL,
} pesec_value_kind_t;

typedef union pesec_value_data
{
    double floating;
    int64_t integer;
    bool boolean;
} pesec_value_data_t;

typedef struct pesec_value
{
    pesec_value_kind_t kind;
    pesec_value_data_t data;
} pesec_value_t;

pesec_value_t pesec_value_new_floating(double f64);

pesec_value_t pesec_value_new_integer(int64_t i64);

pesec_value_t pesec_value_new_bool(bool boolean);

pesec_value_t pesec_value_new_none();

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict burger, size_t size);

#endif // PESEC_VALUE_H
