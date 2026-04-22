/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** get_value.c
*/

#include "dataframe.h"

void *df_get_value(dataframe_t *dataframe, int row, const char *column)
{
    int idx = -1;

    if (!dataframe || !column || row < 0 || row >= (int)dataframe->nb_rows)
        return NULL;
    for (size_t i = 0; i != dataframe->nb_columns; i++) {
        if (strcmp(dataframe->column_names[i], column) == 0) {
            idx = (int)i;
            break;
        }
    }
    if (idx == -1)
        return NULL;
    return dataframe->data[idx][row];
}
