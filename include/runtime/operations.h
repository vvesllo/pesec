#ifndef PESEC_OPERATIONS_H
#define PESEC_OPERATIONS_H

#include "value.h"

bool pesec_value_add(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out);

bool pesec_value_sub(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out);

bool pesec_value_mul(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out);

bool pesec_value_div(const pesec_value_t* restrict left, const pesec_value_t* restrict right, pesec_value_t* restrict out);

#endif // PESEC_OPERATIONS_H
