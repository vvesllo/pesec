#ifndef PESEC_VALUE_H
#define PESEC_VALUE_H

#include <stdint.h>
#include <stddef.h>

typedef enum pesec_value_kind : char
{
    PESEC_VALUE_KIND_NONE,
    PESEC_VALUE_KIND_F64,
    PESEC_VALUE_KIND_I64,
    PESEC_VALUE_KIND_BOOL,
} pesec_value_kind_t;

typedef union pesec_value_data
{
    double f64;
    int64_t i64;
    bool boolean;
} pesec_value_data_t;

typedef struct pesec_value
{
    pesec_value_kind_t kind;
    pesec_value_data_t data;
} pesec_value_t;

pesec_value_t pesec_value_new_f64(double f64);

pesec_value_t pesec_value_new_i64(int64_t i64);

pesec_value_t pesec_value_new_bool(bool boolean);

pesec_value_t pesec_value_new_none();

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict burger, size_t size);

#endif // PESEC_VALUE_H
