/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** info
*/

#include "dataframe.h"

#ifndef INFO_H_
    #define INFO_H_

typedef struct info_s {
    size_t types;
    void(*func)(void);
} info_t;

info_t const handle[] = {
    {BOOL, print_bool_type},
    {INT, print_int_type},
    {UINT, print_uint_type},
    {FLOAT, print_float_type},
    {STRING, print_string_type},
    {UNDEFINED, NULL}
};

#endif /* !INFO_H_ */
