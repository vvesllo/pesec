#include "include/runtime/operations.h"


[[maybe_unused]] static bool pesec_value_is_null(const pesec_value_t value)
{
    return value.kind == PESEC_VALUE_KIND_NONE;
}

bool pesec_value_add(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        out->kind = PESEC_VALUE_KIND_NUMBER;
        out->data.number = left->data.number + right->data.number;
        return true;
    }

    if (left->kind == PESEC_VALUE_KIND_STRING && right->kind == PESEC_VALUE_KIND_STRING)
    {
        out->kind = PESEC_VALUE_KIND_STRING;
        out->data.string = pesec_string_concat(&left->data.string, &right->data.string);

        return true;
    }

    // unsupported types
    return false;
}

bool pesec_value_sub(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        out->kind = PESEC_VALUE_KIND_NUMBER;
        out->data.number = left->data.number - right->data.number;
        return true;
    }

    return false;
}

bool pesec_value_mul(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        out->kind = PESEC_VALUE_KIND_NUMBER;
        out->data.number = left->data.number * right->data.number;
        return true;
    }

    return false;
}

bool pesec_value_div(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out)
{
    if (out == nullptr)
        return false;

    if (left->kind == PESEC_VALUE_KIND_NUMBER && right->kind == PESEC_VALUE_KIND_NUMBER)
    {
        if (right->data.number == 0)
            return false;

        out->kind = PESEC_VALUE_KIND_NUMBER;
        out->data.number = left->data.number / right->data.number;
        return true;
    }

    return false;
}
