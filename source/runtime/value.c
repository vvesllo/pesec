#include "include/runtime/value.h"

#include <stdio.h>

pesec_value_t pesec_value_new_number(const double number)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_NUMBER,
        .data.number = number,
        .ref_count = 1
    };
}

pesec_value_t pesec_value_new_bool(const bool boolean)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_BOOL,
        .data.boolean = boolean,
        .ref_count = 1
    };
}

pesec_value_t pesec_value_new_string(const pesec_string_t string)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_STRING,
        .data.string = string,
        .ref_count = 1
    };
}

pesec_value_t pesec_value_new_function(const pesec_function_t function)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_FUNCTION,
        .data.function = function,
        .ref_count = 1
    };
}

pesec_value_t pesec_value_new_none()
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_NONE,
        .data = {0},
        .ref_count = 1
    };
}

void pesec_value_increase_ref(pesec_value_t* restrict value)
{
    value->ref_count += 1;
}

void pesec_value_decrease_ref(pesec_value_t* restrict value)
{
    value->ref_count -= 1;

    if (value->ref_count == 0)
        pesec_value_destroy(value);
}

void pesec_value_destroy(pesec_value_t* restrict value)
{
    switch (value->kind)
    {
        case PESEC_VALUE_KIND_NONE:
        case PESEC_VALUE_KIND_NUMBER:
        case PESEC_VALUE_KIND_BOOL: break;
        case PESEC_VALUE_KIND_STRING: pesec_string_destroy(&value->data.string);
            break;
        case PESEC_VALUE_KIND_FUNCTION: pesec_function_destroy(&value->data.function);
            break;
    }
}

bool pesec_value_get_bool(const pesec_value_t* restrict value)
{
    switch (value->kind)
    {
        case PESEC_VALUE_KIND_NONE: return false;
        case PESEC_VALUE_KIND_NUMBER: return value->data.number != 0;
        case PESEC_VALUE_KIND_BOOL: return value->data.boolean;
        case PESEC_VALUE_KIND_STRING: return value->data.string.size != 0;
        case PESEC_VALUE_KIND_FUNCTION: return true;
    }

    return false;
}

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict buffer, const size_t size)
{
    switch (value->kind)
    {
        case PESEC_VALUE_KIND_NONE: return snprintf(buffer, size, "<none>");
        case PESEC_VALUE_KIND_NUMBER: return snprintf(buffer, size, "<number:%.10g>", value->data.number);
        case PESEC_VALUE_KIND_BOOL: return snprintf(buffer, size, "<bool:%s>", value->data.boolean ? "true" : "false");
        case PESEC_VALUE_KIND_STRING: return pesec_string_to_cstr(&value->data.string, buffer, size);
        case PESEC_VALUE_KIND_FUNCTION: return snprintf(buffer, size, "<function:%p>", (void*)&value->data.function);
    }
    return 0;
}
