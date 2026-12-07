#include "include/runtime/string.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool pesec_string_is_allocated(const pesec_string_t* restrict string)
{
    return string->capacity > PESEC_STRING_CAPACITY;
}

static char* pesec_string_get_data(pesec_string_t* restrict string)
{
    return pesec_string_is_allocated(string)
               ? string->data.allocated
               : string->data.buffer;
}

static const char* pesec_string_get_const_data(const pesec_string_t* restrict string)
{
    return pesec_string_is_allocated(string)
               ? string->data.allocated
               : string->data.buffer;
}

pesec_string_t pesec_string_new(const pesec_string_view_t string_view)
{
    auto string = (pesec_string_t){
        .data = {},
        .capacity = PESEC_STRING_CAPACITY,
        .size = 0
    };

    if (string_view.size >= PESEC_STRING_CAPACITY)
    {
        string.capacity = string_view.size + 1;
        string.data.allocated = malloc(string.capacity * sizeof(char));

        if (string.data.allocated == nullptr)
        {
            string.capacity = PESEC_STRING_CAPACITY;
            string.size = 0;
            return string;
        }
    }

    char* dest = pesec_string_get_data(&string);
    memcpy(dest, string_view.data, string_view.size);
    dest[string_view.size] = '\0';

    return string;
}

void pesec_string_destroy(pesec_string_t* restrict string)
{
    if (pesec_string_is_allocated(string))
    {
        free(string->data.allocated);
    }

    string->capacity = PESEC_STRING_CAPACITY;
    string->size = 0;
}

size_t pesec_string_to_cstr(const pesec_string_t* restrict string, char* restrict buffer, const size_t size)
{
    return snprintf(buffer, size, "<string:'%s'>", pesec_string_get_const_data((pesec_string_t*)string));
}
