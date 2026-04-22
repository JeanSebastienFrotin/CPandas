/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** duplicate
*/

#include "dataframe.h"

void dup_bool(void **dest, void *src)
{
    bool *ptr = malloc(sizeof(bool));

    if (!ptr)
        return;
    *ptr = *(bool *)src;
    *dest = ptr;
}

void dup_int(void **dest, void *src)
{
    int *nb = malloc(sizeof(int));

    if (!nb)
        return;
    *nb = *(int *)src;
    *dest = nb;
}

void dup_uint(void **dest, void *src)
{
    unsigned int *nb = malloc(sizeof(unsigned int));

    if (!nb)
        return;
    *nb = *(unsigned int *)src;
    *dest = nb;
}

void dup_float(void **dest, void *src)
{
    float *nb = malloc(sizeof(float));

    if (!nb)
        return;
    *nb = *(float *)src;
    *dest = nb;
}

void dup_string(void **dest, void *src)
{
    *dest = strdup((char *)src);
    if (!dest)
        return;
}
