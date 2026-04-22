/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** is_int
*/

#include "dataframe.h"

bool is_int(char *str)
{
    size_t count = 0;

    for (size_t i = 0; str[i] != '\0'; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            count++;
        }
    }
    if (count == 0) {
        dprintf(2, "Must have a digit to cast a string to an int. -> %s\n",
            str);
        return false;
    }
    return true;
}
