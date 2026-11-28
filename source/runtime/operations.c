#include "include/runtime/operations.h"

[[maybe_unused]] static bool pesec_value_is_numeric(const pesec_value_t value)
{
    return value.kind == PESEC_VALUE_KIND_F64 || value.kind == PESEC_VALUE_KIND_I64;
}

[[maybe_unused]] static bool pesec_value_is_null(const pesec_value_t value)
{
    return value.kind == PESEC_VALUE_KIND_NONE;
}

static bool pesec_value_get_numeric(const pesec_value_t value, double* restrict out)
{
    if (value.kind == PESEC_VALUE_KIND_F64)
    {
        *out = value.data.f64;
        return true;
    }
    if (value.kind == PESEC_VALUE_KIND_I64)
    {
        *out = (double)value.data.i64;
        return true;
    }
    return false;
}

bool pesec_value_add(const pesec_value_t left, const pesec_value_t right, pesec_value_t* restrict out)
{
    double left_num;
    double right_num;

    if (!pesec_value_get_numeric(left, &left_num) || !pesec_value_get_numeric(right, &right_num))
        return false;

    if (left.kind == PESEC_VALUE_KIND_F64 || right.kind == PESEC_VALUE_KIND_F64)
    {
        out->kind = PESEC_VALUE_KIND_F64;
        out->data.f64 = left_num + right_num;
    }
    else
    {
        out->kind = PESEC_VALUE_KIND_I64;
        out->data.i64 = (int64_t)(left_num + right_num);
    }

    return true;
}

bool pesec_value_sub(const pesec_value_t left, const pesec_value_t right, pesec_value_t* restrict out)
{
    double left_num;
    double right_num;

    if (!pesec_value_get_numeric(left, &left_num) || !pesec_value_get_numeric(right, &right_num))
        return false;

    if (left.kind == PESEC_VALUE_KIND_F64 || right.kind == PESEC_VALUE_KIND_F64)
    {
        out->kind = PESEC_VALUE_KIND_F64;
        out->data.f64 = left_num - right_num;
    }
    else
    {
        out->kind = PESEC_VALUE_KIND_I64;
        out->data.i64 = (int64_t)(left_num - right_num);
    }

    return true;
}

bool pesec_value_mul(const pesec_value_t left, const pesec_value_t right, pesec_value_t* restrict out)
{
    double left_num;
    double right_num;

    if (!pesec_value_get_numeric(left, &left_num) || !pesec_value_get_numeric(right, &right_num))
        return false;

    if (left.kind == PESEC_VALUE_KIND_F64 || right.kind == PESEC_VALUE_KIND_F64)
    {
        out->kind = PESEC_VALUE_KIND_F64;
        out->data.f64 = left_num * right_num;
    }
    else
    {
        out->kind = PESEC_VALUE_KIND_I64;
        out->data.i64 = (int64_t)(left_num * right_num);
    }

    return true;
}

bool pesec_value_div(const pesec_value_t left, const pesec_value_t right, pesec_value_t* restrict out)
{
    double left_num;
    double right_num;

    if (!pesec_value_get_numeric(left, &left_num) || !pesec_value_get_numeric(right, &right_num))
        return false;

    if (right_num == 0.0)
        return false;

    out->kind = PESEC_VALUE_KIND_F64;
    out->data.f64 = left_num / right_num;

    return true;
}
