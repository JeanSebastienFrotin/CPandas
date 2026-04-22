/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_sort
*/

#include "dataframe.h"

static void swap_rows(dataframe_t *df, size_t r1, size_t r2)
{
    void *tmp = NULL;

    for (size_t col = 0; col < df->nb_columns; col++) {
        tmp = df->data[col][r1];
        df->data[col][r1] = df->data[col][r2];
        df->data[col][r2] = tmp;
    }
}

static void bubble_sort(dataframe_t *df, size_t col, size_t row,
    bool (*sort_func)(void *value1, void *value2))
{
    for (size_t j = row + 1; j < df->nb_rows; j++) {
        if (sort_func(df->data[col][row], df->data[col][j]))
            swap_rows(df, row, j);
    }
}

static void sort_dataframe(dataframe_t *df, size_t col,
    bool (*sort_func)(void *value1, void *value2))
{
    for (size_t row = 0; row + 1 < df->nb_rows; row++)
        bubble_sort(df, col, row, sort_func);
}

dataframe_t *df_sort(dataframe_t *dataframe, const char *column,
    bool (*sort_func)(void *value1, void *value2))
{
    dataframe_t *df_sort = calloc(1, sizeof(dataframe_t));
    size_t idx_columns = 0;

    if (!df_sort || !dataframe || !sort_func)
        return NULL;
    if (check_parameters(dataframe, column, &idx_columns) == EXIT_ERROR
        || !sort_func)
        return NULL;
    if (transfer_info(dataframe, df_sort, dataframe->nb_rows) == EXIT_ERROR)
        return NULL;
    if (transfer_column_types(dataframe, df_sort) == EXIT_ERROR)
        return NULL;
    if (transfer_column_names(dataframe, df_sort) == EXIT_ERROR)
        return NULL;
    if (transfer_data(dataframe, df_sort, dataframe->nb_rows) == EXIT_ERROR)
        return NULL;
    sort_dataframe(df_sort, idx_columns, sort_func);
    return df_sort;
}
