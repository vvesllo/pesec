#ifndef PESEC_STRING_H
#define PESEC_STRING_H

#include "include/common/string_view.h"

constexpr size_t PESEC_STRING_CAPACITY = 64;

typedef struct pesec_string
{
    union
    {
        char* allocated;
        char buffer[PESEC_STRING_CAPACITY];
    } data;

    size_t capacity;
    size_t size;
} pesec_string_t;

pesec_string_t pesec_string_new(const char* restrict cstr, size_t size);

pesec_string_t pesec_string_concat(const pesec_string_t* restrict left, const pesec_string_t* restrict right);

pesec_string_t pesec_string_repeat(const pesec_string_t* restrict string, size_t count);

void pesec_string_destroy(pesec_string_t* restrict string);

size_t pesec_string_to_cstr(const pesec_string_t* restrict string, char* restrict buffer, size_t size);

char pesec_string_at(const pesec_string_t* restrict string, size_t index);

pesec_string_view_t pesec_string_get_string_view(const pesec_string_t* restrict string, size_t begin, size_t length);

#endif // PESEC_STRING_H
