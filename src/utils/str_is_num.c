/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** str_is_num.c
*/

#include "dataframe.h"

static int check_zero(char const *str)
{
    size_t zero = 0;
    size_t j = 0;

    if (str[0] == '-')
        ++j;
    for (; str[j] != '\0' && str[j] != '.'; ++j) {
        if (str[j] == '0')
            ++zero;
    }
    if (zero > 1)
        return 0;
    return 1;
}

int my_str_isnum(char const *str)
{
    size_t i = 0;
    size_t dot = 0;

    if (str == NULL || str[0] == '\0' || str[0] == '.')
        return 0;
    if (str[0] == '-')
        ++i;
    if (!check_zero(str))
        return 0;
    for (; str[i] != '\0'; i++) {
        if (str[i] == '.')
            ++dot;
        if ((str[i] < '0' || str[i] > '9') && str[i] != '.')
            return 0;
    }
    if (str[i - 1] == '.' || dot > 1)
        return 0;
    return 1;
}
