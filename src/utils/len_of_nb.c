/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** len_of_nb
*/

#include "dataframe.h"

size_t len_of_nb(int nb)
{
    size_t i = 1;
    int result = nb;

    if (result < 0) {
        i++;
        result *= -1;
    }
    result /= 10;
    if (result > 0) {
        i += len_of_nb(result);
    }
    return i;
}

int len_of_float(double nbr, int precision)
{
    int int_part = (int)nbr;
    int len = len_of_nb(int_part) + precision + 1;

    return len;
}
