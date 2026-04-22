/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_tail
*/

#include "dataframe.h"

static int transfer_tail_data(dataframe_t *df, dataframe_t *tail, int nb_rows)
{
    int start = df->nb_rows - nb_rows;
    size_t pos[2];

    tail->data = malloc(sizeof(void **) * df->nb_columns);
    if (!tail->data)
        return EXIT_ERROR;
    for (size_t col = 0; col < df->nb_columns; col++) {
        tail->data[col] = malloc(sizeof(void *) * nb_rows);
        if (!tail->data[col])
            return EXIT_ERROR;
        for (int row = 0; row < nb_rows; row++) {
            pos[0] = start + row;
            pos[1] = row;
            duplicate_tail_data(df, tail, pos, col);
        }
    }
    return EXIT_SUCCESS;
}

dataframe_t *df_tail(dataframe_t *dataframe, int nb_rows)
{
    dataframe_t *df_tail = calloc(1, sizeof(dataframe_t));

    if (!df_tail || !dataframe || nb_rows <= 0)
        return NULL;
    if (nb_rows > (int)dataframe->nb_rows)
        nb_rows = dataframe->nb_rows;
    if (transfer_info(dataframe, df_tail, nb_rows) == EXIT_ERROR)
        return NULL;
    if (transfer_column_types(dataframe, df_tail) == EXIT_ERROR)
        return NULL;
    if (transfer_column_names(dataframe, df_tail) == EXIT_ERROR)
        return NULL;
    if (transfer_tail_data(dataframe, df_tail, nb_rows) == EXIT_ERROR)
        return NULL;
    return df_tail;
}
