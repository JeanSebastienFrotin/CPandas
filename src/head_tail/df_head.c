/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_head
*/

#include "dataframe.h"

int transfer_data(dataframe_t *df, dataframe_t *head, int nb_rows)
{
    head->data = malloc(sizeof(void **) * df->nb_columns);
    if (!head->data)
        return EXIT_ERROR;
    for (size_t col = 0; col < df->nb_columns; col++) {
        head->data[col] = malloc(sizeof(void *) * nb_rows);
        if (!head->data[col])
            return EXIT_ERROR;
        for (int row = 0; row < nb_rows; row++)
            duplicate_data(df, head, row, col);
    }
    return EXIT_SUCCESS;
}

dataframe_t *df_head(dataframe_t *dataframe, int nb_rows)
{
    dataframe_t *df_head = calloc(1, sizeof(dataframe_t));

    if (!df_head || !dataframe || nb_rows <= 0)
        return NULL;
    if (nb_rows > (int)dataframe->nb_rows)
        nb_rows = dataframe->nb_rows;
    if (transfer_info(dataframe, df_head, nb_rows) == EXIT_ERROR)
        return NULL;
    if (transfer_column_types(dataframe, df_head) == EXIT_ERROR)
        return NULL;
    if (transfer_column_names(dataframe, df_head) == EXIT_ERROR)
        return NULL;
    if (transfer_data(dataframe, df_head, nb_rows) == EXIT_ERROR)
        return NULL;
    return df_head;
}
