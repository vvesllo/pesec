#ifndef PESEC_FUNCTION_H
#define PESEC_FUNCTION_H

#include "include/ast/types.h"

typedef struct pesec_value pesec_value_t;

typedef struct pesec_function
{
    pesec_node_id_t body_node_id;
} pesec_function_t;

pesec_function_t pesec_function_new(pesec_node_id_t body_node_id);

void pesec_function_destroy(pesec_function_t* restrict function);

#endif // PESEC_FUNCTION_H
