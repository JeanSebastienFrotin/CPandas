/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** unique.h
*/
#include "dataframe.h"

#ifndef UNIQUE_H_
    #define UNIQUE_H_

typedef struct unique_s {
    column_type_t type;
    int (*func)(void *first, void *second);
} unique_t;

static const unique_t unique[] = {
    {BOOL, cmp_bool},
    {INT, cmp_int},
    {UINT, cmp_uint},
    {FLOAT, cmp_float},
    {STRING, cmp_string},
    {UNDEFINED, NULL}
};

#endif
