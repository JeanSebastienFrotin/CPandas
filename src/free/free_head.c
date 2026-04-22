/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** free_head.c
*/

#include "dataframe.h"

void free_head(dataframe_t *df)
{
    for (size_t i = 0; i != df->nb_columns; i++) {
        if (df->column_names[i])
            free(df->column_names[i]);
    }
    free(df);
}
