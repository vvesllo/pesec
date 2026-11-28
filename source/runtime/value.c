#include "include/runtime/value.h"

#include <inttypes.h>
#include <stdio.h>

inline pesec_value_t pesec_value_new_f64(const double f64)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_F64,
        .data.f64 = f64,
    };
}

inline pesec_value_t pesec_value_new_i64(const int64_t i64)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_I64,
        .data.i64 = i64,
    };
}

inline pesec_value_t pesec_value_new_bool(const bool boolean)
{
    return (pesec_value_t){
        .kind = PESEC_VALUE_KIND_BOOL,
        .data.boolean = boolean,
    };
}

inline pesec_value_t pesec_value_new_none()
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
        case PESEC_VALUE_KIND_F64: return snprintf(burger, size, "<f64:%lf>", value->data.f64);
        case PESEC_VALUE_KIND_I64: return snprintf(burger, size, "<i64:%" PRIi64 ">", value->data.i64);
        case PESEC_VALUE_KIND_BOOL: return snprintf(burger, size, "<bool:%s>", value->data.boolean ? "true" : "false");
    }
    return 0;
}
