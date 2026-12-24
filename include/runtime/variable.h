#ifndef PESEC_VARIABLE_H
#define PESEC_VARIABLE_H

#include "value.h"
#include "include/common/string_view.h"

typedef struct pesec_variable
{
    pesec_string_view_t name;
    pesec_value_t value;
    bool constant;
} pesec_variable_t;

pesec_variable_t pesec_variable_new(pesec_string_view_t name, pesec_value_t value, bool constant);

#endif // PESEC_VARIABLE_H
