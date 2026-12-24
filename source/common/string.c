#include "include/common/string.h"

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

pesec_string_t pesec_string_new(const char* restrict cstr, const size_t size)
{
    auto string = (pesec_string_t){
        .data = {},
        .capacity = PESEC_STRING_CAPACITY,
        .size = size
    };

    if (size >= PESEC_STRING_CAPACITY)
    {
        string.capacity = size + 1;
        string.data.allocated = (char*)malloc(string.capacity * sizeof(char));

        if (string.data.allocated == nullptr)
        {
            string.capacity = PESEC_STRING_CAPACITY;
            string.size = size;
            return string;
        }
    }

    char* dest = pesec_string_get_data(&string);
    memcpy(dest, cstr, size);
    dest[size] = '\0';

    return string;
}

pesec_string_t pesec_string_concat(const pesec_string_t* restrict left, const pesec_string_t* restrict right)
{
    const size_t size = left->size + right->size;
    auto string = (pesec_string_t){
        .data = {},
        .capacity = PESEC_STRING_CAPACITY,
        .size = size
    };

    if (size >= PESEC_STRING_CAPACITY)
    {
        string.capacity = size + 1;
        string.data.allocated = (char*)malloc(string.capacity * sizeof(char));

        if (string.data.allocated == nullptr)
        {
            string.capacity = PESEC_STRING_CAPACITY;
            string.size = size;
            return string;
        }
    }

    char* dest = pesec_string_get_data(&string);

    memcpy(dest, pesec_string_get_const_data(left), left->size);
    memcpy(dest + left->size, pesec_string_get_const_data(right), right->size);

    dest[size] = '\0';

    return string;
}

pesec_string_t pesec_string_repeat(const pesec_string_t* restrict string, const size_t count)
{
    const size_t size = string->size * count;
    auto repeat_string = (pesec_string_t){
        .data = {},
        .capacity = PESEC_STRING_CAPACITY,
        .size = size
    };

    if (size >= PESEC_STRING_CAPACITY)
    {
        repeat_string.capacity = size + 1;
        repeat_string.data.allocated = (char*)malloc(repeat_string.capacity * sizeof(char));

        if (repeat_string.data.allocated == nullptr)
        {
            repeat_string.capacity = PESEC_STRING_CAPACITY;
            repeat_string.size = size;
            return repeat_string;
        }
    }

    char* dest = pesec_string_get_data(&repeat_string);

    for (size_t i = 0; i < count; i++)
    {
        memcpy(dest + i * string->size, pesec_string_get_const_data(string), string->size);
    }

    dest[size] = '\0';

    return repeat_string;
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
    return snprintf(buffer, size, "<string:'%s'>", pesec_string_get_const_data(string));
}

char pesec_string_at(const pesec_string_t* restrict string, const size_t index)
{
    if (index < string->size)
        return pesec_string_get_const_data(string)[index];
    return '\0';
}

pesec_string_view_t pesec_string_get_string_view(
    const pesec_string_t* restrict string,
    const size_t begin,
    const size_t length
)
{
    return pesec_string_view_new(
        pesec_string_get_const_data(string) + begin,
        length
    );
}
