/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** free_array.c
*/

#include "dataframe.h"

void free_array(char **array)
{
    for (size_t i = 0; array[i]; i++)
        free(array[i]);
    free(array);
}
