/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** string_cast
*/

#include "dataframe.h"

static int string_to_float(void **data)
{
    char *str = (char *)(*data);
    float *nb = malloc(sizeof(float));

    if (!nb)
        return EXIT_ERROR;
    *nb = my_getflt(str);
    if (!is_int(str)) {
        dprintf(2, "Must have a digit to cast a string into a float -> %s\n",
            str);
        free(nb);
        return EXIT_ERROR;
    }
    free(*data);
    *data = nb;
    return EXIT_SUCCESS;
}

int float_to_string(void **data, bool reverse)
{
    float value = *(float *)(*data);
    char *str = NULL;
    size_t len = 0;

    if (reverse)
        return string_to_float(data);
    len = snprintf(NULL, 0, "%.2f", value);
    str = malloc(len + 1);
    if (!str)
        return EXIT_ERROR;
    snprintf(str, len + 1, "%.2f", value);
    free(*data);
    *data = str;
    return EXIT_SUCCESS;
}

static bool check_error(char *str, long nb)
{
    if (!is_int(str)) {
        dprintf(2, "Must have a digit to cast a string into an int. -> %s\n",
            str);
        return true;
    }
    if (nb < 0) {
        dprintf(2, "Must have a number superior to 0 to cast to uint -> %ld\n",
            nb);
        return true;
    }
    return false;
}

static int string_to_uint(void **data)
{
    int nb = 0;
    char *str = NULL;
    unsigned int value = 0;

    str = (char *)(*data);
    nb = my_getnbr(str);
    if (check_error(str, nb))
        return EXIT_ERROR;
    value = (unsigned int)nb;
    dup_uint(data, &value);
    free(str);
    return EXIT_SUCCESS;
}

int uint_to_string(void **data, bool reverse)
{
    unsigned int nb = 0;
    size_t len = 0;
    char *newstr = NULL;

    if (reverse)
        return string_to_uint(data);
    nb = *(unsigned int *)(*data);
    len = len_of_nb(nb);
    newstr = malloc(sizeof(char) * (len + 1));
    if (!newstr)
        return EXIT_ERROR;
    snprintf(newstr, len + 1, "%u", nb);
    free(*data);
    *data = newstr;
    return EXIT_SUCCESS;
}

static int string_to_bool(void **data)
{
    char *str = (char *)(*data);
    bool value = false;

    if (strcmp(str, "true") == 0 || strcmp(str, "True") == 0) {
        value = true;
        dup_bool(data, &value);
        return EXIT_SUCCESS;
    }
    if (strcmp(str, "false") == 0 || strcmp(str, "False") == 0) {
        value = false;
        dup_bool(data, &value);
        return EXIT_SUCCESS;
    }
    return EXIT_ERROR;
}

int bool_to_string(void **data, bool reverse)
{
    bool value = *(bool *)(*data);
    char *str = NULL;

    if (reverse)
        return string_to_bool(data);
    if (value) {
        str = strdup("true");
        if (!str)
            return EXIT_ERROR;
        free(*data);
        *data = str;
        return EXIT_SUCCESS;
    }
    str = strdup("false");
    if (!str)
        return EXIT_ERROR;
    free(*data);
    *data = str;
    return EXIT_SUCCESS;
}
