/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** moyenne.c
*/

#include "dataframe.h"

int moyenne(dataframe_t *df, const char *column)
{
    size_t i = 0;
    size_t total;

    for (; df->column_names != NULL; i++) {
        if (strcmp(df->column_names, column))
            break;
    }
    if (df->column_types[i] != INT)
        return EXIT_ERROR;
    for (size_t j = 0; j != df->nb_rows; j++) {
        total += *(int *)df->data[i][j];
    }
    total /= df->nb_rows;
    printf("total -> %zu\n", total);
    return EXIT_SUCCESS;
}