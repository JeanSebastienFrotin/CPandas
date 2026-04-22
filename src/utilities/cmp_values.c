/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** cmp_values.c
*/

#include "dataframe.h"

int cmp_string(void *first, void *second)
{
    return strcmp((char *)first, (char *)second) == 0;
}

int cmp_int(void *first, void *second)
{
    return *(int *)first == *(int *)second;
}

int cmp_uint(void *first, void *second)
{
    return *(unsigned int *)first == *(unsigned int *)second;
}

int cmp_float(void *first, void *second)
{
    return *(float *)first == *(float *)second;
}

int cmp_bool(void *first, void *second)
{
    return *(bool *)first == *(bool *)second;
}
