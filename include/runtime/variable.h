#ifndef PESEC_VARIABLE_H
#define PESEC_VARIABLE_H

#include <stdint.h>

#include "value.h"
#include "include/common/string_view.h"

typedef enum pesec_variable_result : char
{
    PESEC_VARIABLE_RESULT_SUCCESS,
    PESEC_VARIABLE_RESULT_TYPE_MISMATCH,
    PESEC_VARIABLE_RESULT_VALUE_NOT_FITS,
} pesec_variable_result_t;

typedef enum pesec_variable_kind : char
{
    PESEC_VARIABLE_KIND_I8,
    PESEC_VARIABLE_KIND_I16,
    PESEC_VARIABLE_KIND_I32,
    PESEC_VARIABLE_KIND_I64,

    PESEC_VARIABLE_KIND_U8,
    PESEC_VARIABLE_KIND_U16,
    PESEC_VARIABLE_KIND_U32,
    PESEC_VARIABLE_KIND_U64,

    PESEC_VARIABLE_KIND_F32,
    PESEC_VARIABLE_KIND_F64,

    PESEC_VARIABLE_KIND_BOOL,
} pesec_variable_kind_t;

typedef union pesec_variable_data
{
    int8_t i8;
    int16_t i16;
    int32_t i32;
    int64_t i64;

    uint8_t u8;
    uint16_t u16;
    uint32_t u32;
    uint64_t u64;

    double f64;
    float f32;

    bool boolean;
} pesec_variable_data_t;

typedef struct pesec_variable
{
    pesec_string_view_t name;
    pesec_variable_kind_t kind;
    pesec_variable_data_t data;
    bool is_null;
} pesec_variable_t;

pesec_variable_t pesec_variable_new_i8(pesec_string_view_t name, int8_t value);
pesec_variable_t pesec_variable_new_i16(pesec_string_view_t name, int16_t value);
pesec_variable_t pesec_variable_new_i32(pesec_string_view_t name, int32_t value);
pesec_variable_t pesec_variable_new_i64(pesec_string_view_t name, int64_t value);

pesec_variable_t pesec_variable_new_u8(pesec_string_view_t name, uint8_t value);
pesec_variable_t pesec_variable_new_u16(pesec_string_view_t name, uint16_t value);
pesec_variable_t pesec_variable_new_u32(pesec_string_view_t name, uint32_t value);
pesec_variable_t pesec_variable_new_u64(pesec_string_view_t name, uint64_t value);

pesec_variable_t pesec_variable_new_f32(pesec_string_view_t name, float value);
pesec_variable_t pesec_variable_new_f64(pesec_string_view_t name, double value);

pesec_variable_t pesec_variable_new_bool(pesec_string_view_t name, bool value);

pesec_value_t pesec_variable_to_value(const pesec_variable_t* restrict variable);

pesec_variable_result_t pesec_variable_assign_value(pesec_variable_t* restrict variable, pesec_value_t value);

#endif // PESEC_VARIABLE_H
