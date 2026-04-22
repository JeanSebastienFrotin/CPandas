/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** to_type
*/

#include "dataframe.h"

#ifndef TO_TYPE_H_
    #define TO_TYPE_H_

typedef struct cast_s {
    column_type_t type;
    column_type_t downcast;
    int(*func)(void **, bool);
} cast_t;

static cast_t const handle[] = {
    {INT, STRING, int_to_string},
    {INT, BOOL, int_to_bool},
    {INT, FLOAT, int_to_float},
    {INT, UINT, int_to_uint},
    {FLOAT, UINT, float_to_uint},
    {FLOAT, STRING, float_to_string},
    {UINT, STRING, uint_to_string},
    {BOOL, STRING, bool_to_string},
    {UNDEFINED, UNDEFINED, NULL}
};

// float to bool

#endif /* !TO_TYPE_H_ */
