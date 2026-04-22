/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** int_cast
*/

#include "dataframe.h"

static int string_to_int(void **data)
{
    int nb = 0;
    char *str = NULL;

    str = (char *)(*data);
    nb = my_getnbr(str);
    if (!is_int(str))
        return EXIT_ERROR;
    dup_int(data, &nb);
    free(str);
    return EXIT_SUCCESS;
}

int int_to_string(void **data, bool reverse)
{
    int nb = 0;
    size_t len = 0;
    char *newstr = NULL;

    if (reverse)
        return string_to_int(data);
    nb = *(int *)(*data);
    len = len_of_nb(nb);
    newstr = malloc(sizeof(char) * (len + 1));
    if (!newstr)
        return EXIT_ERROR;
    snprintf(newstr, len + 1, "%d", nb);
    free(*data);
    *data = newstr;
    return EXIT_SUCCESS;
}

static int bool_to_int(void **data)
{
    bool value = *(bool *)(*data);
    int *nb = malloc(sizeof(int));

    if (!nb)
        return EXIT_ERROR;
    if (value)
        *nb = 1;
    else
        *nb = 0;
    free(*data);
    *data = nb;
    return EXIT_SUCCESS;
}

int int_to_bool(void **data, bool reverse)
{
    int nb = 0;
    bool value = false;

    if (reverse)
        return bool_to_int(data);
    nb = *(int *)(*data);
    if (nb >= 1) {
        value = true;
        dup_bool(data, &value);
        return EXIT_SUCCESS;
    }
    value = false;
    dup_bool(data, &value);
    return EXIT_SUCCESS;
}

static int float_to_int(void **data)
{
    float value = *(float *)(*data);
    int *nb = malloc(sizeof(int));

    if (!nb)
        return EXIT_ERROR;
    *nb = (int)value;
    free(*data);
    *data = nb;
    return EXIT_SUCCESS;
}

int int_to_float(void **data, bool reverse)
{
    int nb = 0;
    float *new_nb = 0;

    if (reverse)
        return float_to_int(data);
    nb = *(int *)(*data);
    new_nb = malloc(sizeof(float));
    if (!new_nb)
        return EXIT_ERROR;
    *new_nb = (float)nb;
    free(*data);
    *data = new_nb;
    return EXIT_SUCCESS;
}

static int uint_to_int(void **data)
{
    unsigned int value = *(unsigned int *)(*data);
    int *nb = malloc(sizeof(int));

    if (!nb)
        return EXIT_ERROR;
    *nb = (int)value;
    free(*data);
    *data = nb;
    return EXIT_SUCCESS;
}

int int_to_uint(void **data, bool reverse)
{
    int value = *(int *)(*data);

    if (reverse)
        return uint_to_int(data);
    if (value < 0) {
        dprintf(2, "Must have a number superior to 0 to cast to uint -> %d\n",
            value);
        return EXIT_ERROR;
    }
    dup_uint(data, &value);
    return EXIT_SUCCESS;
}

static int uint_to_float(void **data)
{
    unsigned int value = *(unsigned int *)(*data);
    float *nb = malloc(sizeof(float));

    if (!nb)
        return EXIT_ERROR;
    *nb = value;
    free(*data);
    *data = nb;
    return EXIT_SUCCESS;
}

int float_to_uint(void **data, bool reverse)
{
    float value = 0;
    unsigned int *nb = 0;

    if (reverse)
        return uint_to_float(data);
    value = *(float *)(*data);
    if (value < 0) {
        dprintf(2, "Must have a number superior to 0 to cast to uint -> %.2f\n",
            value);
        return EXIT_ERROR;
    }
    nb = malloc(sizeof(unsigned int));
    if (!nb)
        return EXIT_ERROR;
    *nb = (unsigned int)value;
    free(*data);
    *data = nb;
    return EXIT_SUCCESS;
}
