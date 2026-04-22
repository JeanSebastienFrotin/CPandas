/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** write
*/

#include "dataframe.h"

#ifndef WRITE_H_
    #define WRITE_H_

typedef struct write_s {
    size_t types;
    void(*func)(void *, dataframe_t *, FILE *, size_t);
} write_t;

static const write_t handle[] = {
    {BOOL, print_bool},
    {INT, print_int},
    {UINT, print_uint},
    {FLOAT, print_float},
    {STRING, print_string},
    {UNDEFINED, NULL}
};

#endif /* !WRITE_H_ */
