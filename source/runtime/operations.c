#include "include/runtime/operations.h"

[[maybe_unused]] static bool pesec_value_is_numeric(const pesec_value_t value)
{
    return value.kind == PESEC_VALUE_KIND_FLOATING || value.kind == PESEC_VALUE_KIND_INTEGER;
}

[[maybe_unused]] static bool pesec_value_is_null(const pesec_value_t value)
{
    return value.kind == PESEC_VALUE_KIND_NONE;
}

static bool pesec_value_get_numeric(const pesec_value_t value, double* restrict out)
{
    if (value.kind == PESEC_VALUE_KIND_FLOATING)
    {
        *out = value.data.floating;
        return true;
    }
    if (value.kind == PESEC_VALUE_KIND_INTEGER)
    {
        *out = (double)value.data.integer;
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

    if (left.kind == PESEC_VALUE_KIND_FLOATING || right.kind == PESEC_VALUE_KIND_FLOATING)
    {
        out->kind = PESEC_VALUE_KIND_FLOATING;
        out->data.floating = left_num + right_num;
    }
    else
    {
        out->kind = PESEC_VALUE_KIND_INTEGER;
        out->data.integer = (int64_t)(left_num + right_num);
    }

    return true;
}

bool pesec_value_sub(const pesec_value_t left, const pesec_value_t right, pesec_value_t* restrict out)
{
    double left_num;
    double right_num;

    if (!pesec_value_get_numeric(left, &left_num) || !pesec_value_get_numeric(right, &right_num))
        return false;

    if (left.kind == PESEC_VALUE_KIND_FLOATING || right.kind == PESEC_VALUE_KIND_FLOATING)
    {
        out->kind = PESEC_VALUE_KIND_FLOATING;
        out->data.floating = left_num - right_num;
    }
    else
    {
        out->kind = PESEC_VALUE_KIND_INTEGER;
        out->data.integer = (int64_t)(left_num - right_num);
    }

    return true;
}

bool pesec_value_mul(const pesec_value_t left, const pesec_value_t right, pesec_value_t* restrict out)
{
    double left_num;
    double right_num;

    if (!pesec_value_get_numeric(left, &left_num) || !pesec_value_get_numeric(right, &right_num))
        return false;

    if (left.kind == PESEC_VALUE_KIND_FLOATING || right.kind == PESEC_VALUE_KIND_FLOATING)
    {
        out->kind = PESEC_VALUE_KIND_FLOATING;
        out->data.floating = left_num * right_num;
    }
    else
    {
        out->kind = PESEC_VALUE_KIND_INTEGER;
        out->data.integer = (int64_t)(left_num * right_num);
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

    out->kind = PESEC_VALUE_KIND_FLOATING;
    out->data.floating = left_num / right_num;

    return true;
}
