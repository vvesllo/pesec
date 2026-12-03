#include "include/runtime/variable.h"
#include "include/runtime/value.h"

pesec_variable_t pesec_variable_new(const pesec_string_view_t name, const pesec_value_t value)
{
    return (pesec_variable_t){
        .name = name,
        .value = value,
    };
}
