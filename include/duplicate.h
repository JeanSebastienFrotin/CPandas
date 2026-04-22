/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** duplicate
*/

#include "dataframe.h"

#ifndef DUPLICATE_H_
    #define DUPLICATE_H_

typedef struct duplicate_s {
    column_type_t type;
    void (*func)(void **dest, void *src);
} duplicate_t;

static const duplicate_t tab[] = {
    {BOOL, dup_bool},
    {INT, dup_int},
    {UINT, dup_uint},
    {FLOAT, dup_float},
    {STRING, dup_string},
    {UNDEFINED, NULL}
};

#endif /* !DUPLICATE_H_ */
