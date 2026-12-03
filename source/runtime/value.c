#include "include/runtime/value.h"

#include <stdio.h>

pesec_value_t pesec_value_new_number(const double number)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_NUMBER,
        .data.number = number,
    };
}

pesec_value_t pesec_value_new_bool(const bool boolean)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_BOOL,
        .data.boolean = boolean,
    };
}

pesec_value_t pesec_value_new_none()
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_NONE,
        .data.boolean = false,
    };
}

bool pesec_value_get_bool(const pesec_value_t* restrict value)
{
    switch (value->kind)
    {
        case PESEC_VALUE_KIND_NONE: return false;
        case PESEC_VALUE_KIND_NUMBER: return value->data.number != 0;
        case PESEC_VALUE_KIND_BOOL: return value->data.boolean;
    }

    // unknown type
    return false;
}

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict buffer, const size_t size)
{
    switch (value->kind)
    {
        case PESEC_VALUE_KIND_NONE: return snprintf(buffer, size, "<none>");
        case PESEC_VALUE_KIND_NUMBER: return snprintf(buffer, size, "<number:%lf>", value->data.number);
        case PESEC_VALUE_KIND_BOOL: return snprintf(buffer, size, "<bool:%s>", value->data.boolean ? "true" : "false");
    }
    return 0;
}
