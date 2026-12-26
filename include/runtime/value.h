#ifndef PESEC_VALUE_H
#define PESEC_VALUE_H

#include "function.h"
#include "include/common/string.h"

typedef enum pesec_value_kind : char
{
    PESEC_VALUE_KIND_NONE,
    PESEC_VALUE_KIND_NUMBER,
    PESEC_VALUE_KIND_BOOL,
    PESEC_VALUE_KIND_STRING,
    PESEC_VALUE_KIND_FUNCTION,
} pesec_value_kind_t;

typedef union pesec_value_data
{
    double number;
    bool boolean;
    pesec_string_t string;
    pesec_function_t function;
} pesec_value_data_t;

typedef struct pesec_value
{
    pesec_value_kind_t kind;
    pesec_value_data_t data;
    size_t ref_count;
} pesec_value_t;

pesec_value_t pesec_value_new_number(double number);

pesec_value_t pesec_value_new_bool(bool boolean);

pesec_value_t pesec_value_new_string(pesec_string_t string);

pesec_value_t pesec_value_new_function(pesec_function_t function);

pesec_value_t pesec_value_new_none();

void pesec_value_increase_ref(pesec_value_t* restrict value);

void pesec_value_decrease_ref(pesec_value_t* restrict value);

void pesec_value_destroy(pesec_value_t* restrict value);

bool pesec_value_get_bool(const pesec_value_t* restrict value);

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict buffer, size_t size);

#endif // PESEC_VALUE_H
