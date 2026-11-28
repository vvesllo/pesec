#include "include/runtime/variable.h"
#include "include/runtime/value.h"

inline pesec_variable_t pesec_variable_new_i8(const pesec_string_view_t name, const int8_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_I8,
        .data.i8 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_i16(const pesec_string_view_t name, const int16_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_I16,
        .data.i16 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_i32(const pesec_string_view_t name, const int32_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_I32,
        .data.i32 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_i64(const pesec_string_view_t name, const int64_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_I64,
        .data.i64 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_u8(const pesec_string_view_t name, const uint8_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_U8,
        .data.u8 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_u16(const pesec_string_view_t name, const uint16_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_U16,
        .data.u16 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_u32(const pesec_string_view_t name, const uint32_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_U32,
        .data.u32 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_u64(const pesec_string_view_t name, const uint64_t value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_U64,
        .data.u64 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_f32(const pesec_string_view_t name, const float value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_F32,
        .data.f32 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_f64(const pesec_string_view_t name, const double value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_F64,
        .data.f64 = value,
        .is_null = false,
    };
}

inline pesec_variable_t pesec_variable_new_bool(const pesec_string_view_t name, const bool value)
{
    return (pesec_variable_t){
        .name = name,
        .kind = PESEC_VARIABLE_KIND_BOOL,
        .data.boolean = value,
        .is_null = false,
    };
}

pesec_value_t pesec_variable_to_value(const pesec_variable_t* restrict variable)
{
    switch (variable->kind)
    {
        case PESEC_VARIABLE_KIND_I8: return pesec_value_new_integer(variable->data.i8);
        case PESEC_VARIABLE_KIND_I16: return pesec_value_new_integer(variable->data.i16);
        case PESEC_VARIABLE_KIND_I32: return pesec_value_new_integer(variable->data.i32);
        case PESEC_VARIABLE_KIND_I64: return pesec_value_new_integer(variable->data.i64);
        case PESEC_VARIABLE_KIND_U8: return pesec_value_new_integer(variable->data.u8);
        case PESEC_VARIABLE_KIND_U16: return pesec_value_new_integer(variable->data.u16);
        case PESEC_VARIABLE_KIND_U32: return pesec_value_new_integer(variable->data.u32);
        case PESEC_VARIABLE_KIND_U64: return pesec_value_new_integer(variable->data.u64);
        case PESEC_VARIABLE_KIND_F32: return pesec_value_new_floating(variable->data.f32);
        case PESEC_VARIABLE_KIND_F64: return pesec_value_new_floating(variable->data.f64);
        case PESEC_VARIABLE_KIND_BOOL: return pesec_value_new_bool(variable->data.boolean);
    }
    return pesec_value_new_none();
}

// I hate this code
// vvvvvvvvvvvvvvvv

pesec_variable_result_t pesec_variable_assign_value(pesec_variable_t* restrict variable, const pesec_value_t value)
{
    if (value.kind == PESEC_VALUE_KIND_NONE)
    {
        variable->is_null = true;
        variable->data.boolean = false;
        return PESEC_VARIABLE_RESULT_SUCCESS;
    }

    switch (variable->kind)
    {
        case PESEC_VARIABLE_KIND_I8: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < INT8_MIN || int_value > INT8_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.i8 = (int8_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_I16: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < INT16_MIN || int_value > INT16_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.i16 = (int16_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_I32: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < INT32_MIN || int_value > INT32_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.i32 = (int32_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_I64: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < INT64_MIN || int_value > INT64_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.i64 = (int64_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_U8: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < 0 || int_value > UINT8_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.u8 = (uint8_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_U16: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < 0 || int_value > UINT16_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.u16 = (uint16_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_U32: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < 0 || int_value > UINT32_MAX) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.u32 = (uint32_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_U64: {
            if (value.kind != PESEC_VALUE_KIND_INTEGER) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            const int64_t int_value = value.data.integer;
            if (int_value < 0) return PESEC_VARIABLE_RESULT_VALUE_NOT_FITS;
            variable->data.u64 = (uint64_t)int_value;
            break;
        }
        case PESEC_VARIABLE_KIND_F32:
            if (value.kind != PESEC_VALUE_KIND_FLOATING)
                return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            variable->data.f32 = (float)value.data.floating;
            break;
        case PESEC_VARIABLE_KIND_F64:
            if (value.kind != PESEC_VALUE_KIND_FLOATING)
                return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            variable->data.f64 = (double)value.data.floating;
            break;
        case PESEC_VARIABLE_KIND_BOOL:
            if (value.kind != PESEC_VALUE_KIND_BOOL) return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
            variable->data.boolean = value.data.boolean;
            break;
        default:
            return PESEC_VARIABLE_RESULT_TYPE_MISMATCH;
    }

    variable->is_null = false;
    return PESEC_VARIABLE_RESULT_SUCCESS;
}
