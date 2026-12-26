#include "include/runtime/function.h"


pesec_function_t pesec_function_new(const pesec_node_id_t body_node_id)
{
    return (pesec_function_t){
        .body_node_id = body_node_id,
    };
}

void pesec_function_destroy(pesec_function_t* restrict function)
{
    (void)function;
}
