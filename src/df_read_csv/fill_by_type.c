/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** fill_by_type.c
*/

#include "dataframe.h"

static bool get_bool(const char *array)
{
    if (strcmp(array, "true") == 0 || strcmp(array, "True") == 0)
        return true;
    return false;
}

bool fill_bool(void **column, const char *array)
{
    bool *value = malloc(sizeof(bool));

    if (!value)
        return false;
    *value = get_bool(array);
    *column = value;
    return true;
}

bool fill_int(void **column, const char *array)
{
    int *value = malloc(sizeof(int));

    if (!value)
        return false;
    *value = atoi(array);
    *column = value;
    return true;
}

bool fill_uint(void **column, const char *array)
{
    unsigned int *value = malloc(sizeof(unsigned int));

    if (!value)
        return false;
    *value = (unsigned int)atoi(array);
    *column = value;
    return true;
}

bool fill_float(void **column, const char *array)
{
    float *value = malloc(sizeof(float));

    if (!value)
        return false;
    *value = atof(array);
    *column = value;
    return true;
}

bool fill_string(void **column, const char *array)
{
    *column = strdup(array);
    if (!*column)
        return false;
    return true;
}
