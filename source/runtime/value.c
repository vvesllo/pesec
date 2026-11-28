#include "include/runtime/value.h"

#include <inttypes.h>
#include <stdio.h>

pesec_value_t pesec_value_new_floating(const double f64)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_FLOATING,
        .data.floating = f64,
    };
}

pesec_value_t pesec_value_new_integer(const int64_t i64)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_INTEGER,
        .data.integer = i64,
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

size_t pesec_value_to_cstr(const pesec_value_t* restrict value, char* restrict burger, const size_t size)
{
    switch (value->kind)
    {
        case PESEC_VALUE_KIND_NONE: return snprintf(burger, size, "<none>");
        case PESEC_VALUE_KIND_FLOATING: return snprintf(burger, size, "<float:%lf>", value->data.floating);
        case PESEC_VALUE_KIND_INTEGER: return snprintf(burger, size, "<int:%" PRIi64 ">", value->data.integer);
        case PESEC_VALUE_KIND_BOOL: return snprintf(burger, size, "<bool:%s>", value->data.boolean ? "true" : "false");
    }
    return 0;
}
