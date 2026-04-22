/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_free
*/

#include "dataframe.h"

static void free_data(dataframe_t *df, size_t i)
{
    if (df->data && df->data[i]) {
        for (size_t j = 0; j < df->nb_rows; j++)
            free(df->data[i][j]);
        free(df->data[i]);
    }
}

void df_free(dataframe_t *df)
{
    if (!df)
        return;
    for (size_t i = 0; i < df->nb_columns; i++)
        free_data(df, i);
    free(df->data);
    for (size_t i = 0; i < df->nb_columns; i++)
        free(df->column_names[i]);
    free(df->column_names);
    free(df->column_types);
    free(df->separator);
    free(df);
}
