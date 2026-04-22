/*
** EPITECH PROJECT, 2025
** G-MUL-100-PAR-1-1-myradar-8
** File description:
** my_getflt
*/

#include <float.h>
#include "dataframe.h"

static int is_num(char const *str)
{
    if (!str)
        return 0;
    return (str[0] >= '0' && str[0] <= '9');
}

static int find_start(char const *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (is_num(&str[i]) == 1)
            return i;
    return -1;
}

static void get_flt(char nb, double *nbr, bool point, double *div)
{
    if (point) {
        *nbr += (nb - '0') / (*div);
        *div *= 10;
    } else {
        *nbr = ((*nbr * 10) + nb - '0');
    }
}

static int check_max(double *nbr)
{
    if (*nbr > FLT_MAX || *nbr < -FLT_MAX) {
        *nbr = 0;
        return 84;
    }
    return 0;
}

static void fill_get_float(char const *str, double *nbr)
{
    bool point = false;
    double div = 10;
    int i = find_start(str);

    if (i == -1)
        return;
    for (; str[i] != '\0'; i++) {
        if (str[i] == '.' && point == false) {
            point = true;
            continue;
        }
        if (is_num(&str[i]) == 1) {
            get_flt(str[i], nbr, point, &div);
        } else {
            break;
        }
        if (check_max(nbr) == 84)
            break;
    }
}

float my_getflt(char const *str)
{
    double nbr = 0;

    if (!str)
        return 0;
    fill_get_float(str, &nbr);
    if (check_max(&nbr) == 84)
        return 0;
    return (float)nbr;
}
