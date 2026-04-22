/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** get_values.c
*/

#include "dataframe.h"

void **df_get_values(dataframe_t *dataframe, const char *column)
{
    int idx = -1;
    void **data = NULL;

    if (!dataframe || !column)
        return NULL;
    for (size_t i = 0; i != dataframe->nb_columns; i++) {
        if (strcmp(dataframe->column_names[i], column) == 0) {
            idx = (int)i;
            break;
        }
    }
    if (idx == -1)
        return NULL;
    data = malloc(sizeof(void *) * (dataframe->nb_rows + 1));
    if (!data)
        return NULL;
    for (size_t i = 0; i != dataframe->nb_rows; i++)
        data[i] = dataframe->data[idx][i];
    data[dataframe->nb_rows] = NULL;
    return data;
}
