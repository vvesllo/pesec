#include "include/runtime/operations.h"


[[maybe_unused]] static bool pesec_value_is_null(const pesec_value_t value)
{
    return value.kind == PESEC_VALUE_KIND_NONE;
}

bool pesec_value_add(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        *out = pesec_value_new_number(left->data.number + right->data.number);
        return true;
    }

    if (left->kind == PESEC_VALUE_KIND_STRING && right->kind == PESEC_VALUE_KIND_STRING)
    {
        *out = pesec_value_new_string(pesec_string_concat(&left->data.string, &right->data.string));
        return true;
    }

    // unsupported types
    return false;
}

bool pesec_value_sub(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        *out = pesec_value_new_number(left->data.number - right->data.number);
        return true;
    }

    return false;
}

bool pesec_value_mul(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        *out = pesec_value_new_number(left->data.number * right->data.number);
        return true;
    }
    if (left->kind == PESEC_VALUE_KIND_STRING && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        if (right->data.number < 0)
            return false;

        *out = pesec_value_new_string(pesec_string_repeat(&left->data.string, (size_t)right->data.number));
        return true;
    }

    return false;
}

bool pesec_value_div(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        if (right->data.number == 0)
            return false;

        *out = pesec_value_new_number(left->data.number / right->data.number);
        return true;
    }

    return false;
}
