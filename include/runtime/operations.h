#ifndef PESEC_OPERATIONS_H
#define PESEC_OPERATIONS_H

#include "value.h"

bool pesec_value_add(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out);

bool pesec_value_sub(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out);

bool pesec_value_mul(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out);

bool pesec_value_div(pesec_value_t* restrict left, pesec_value_t* restrict right, pesec_value_t* restrict out);

#endif // PESEC_OPERATIONS_H
