/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** cut_new_line
*/

#include "dataframe.h"

void cut_new_line(char *line, ssize_t read)
{
    if ((line)[read - 1] == '\n')
        (line)[read - 1] = '\0';
}
