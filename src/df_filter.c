/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_filter
*/

#include "dataframe.h"

int check_parameters(dataframe_t *df, const char *column,
    size_t *idx_column)
{
    bool exist = false;

    if (!df || !column || column[0] == '\0')
        return EXIT_ERROR;
    for (size_t i = 0; i != df->nb_columns; ++i) {
        if (strcmp(column, df->column_names[i]) == 0) {
            *idx_column = i;
            exist = true;
            break;
        }
    }
    if (!exist)
        return EXIT_ERROR;
    return EXIT_SUCCESS;
}

static size_t count_filtered_rows(dataframe_t *df,
    bool(*filter_func)(void *value), size_t cols)
{
    size_t new_rows = 0;

    for (size_t row = 0; row < df->nb_rows; row++) {
        if (filter_func(df->data[cols][row]))
            ++new_rows;
    }
    return new_rows;
}

static int transfer_basic_info(dataframe_t *df, dataframe_t *filter,
    size_t nb_rows)
{
    if (transfer_info(df, filter, (int)nb_rows) == EXIT_ERROR)
        return EXIT_ERROR;
    if (transfer_column_types(df, filter) == EXIT_ERROR)
        return EXIT_ERROR;
    if (transfer_column_names(df, filter) == EXIT_ERROR)
        return EXIT_ERROR;
    return EXIT_SUCCESS;
}

static dataframe_t *allocate_new_df(dataframe_t *df, size_t nb_rows)
{
    dataframe_t *filter = calloc(1, sizeof(dataframe_t));

    if (!filter)
        return NULL;
    filter->nb_rows = nb_rows;
    filter->nb_columns = df->nb_columns;
    filter->data = malloc(sizeof(void **) * df->nb_columns);
    if (!filter->data)
        return NULL;
    for (size_t col = 0; col < df->nb_columns; col++) {
        filter->data[col] = malloc(sizeof(void *) * nb_rows);
        if (!filter->data[col])
            return NULL;
    }
    return filter;
}

static void fill_filtered_data(dataframe_t *df, dataframe_t *filter,
    bool(*filter_func)(void *value), size_t idx[3])
{
    size_t row = idx[0];
    size_t index = idx[1];
    size_t idx_column = idx[2];
    size_t rows[2] = {row, index};

    if (filter_func(df->data[idx_column][row])) {
        for (size_t col = 0; col < df->nb_columns; col++)
            duplicate_filtered_data(df, filter, rows, col);
        idx[1]++;
    }
}

static int transfer_filtered_data(dataframe_t *df, dataframe_t *filter,
    bool(*filter_func)(void *value), size_t idx_column)
{
    size_t idx[3] = {0, 0, idx_column};

    for (idx[0] = 0; idx[0] < df->nb_rows; idx[0]++)
        fill_filtered_data(df, filter, filter_func, idx);
    return EXIT_SUCCESS;
}

dataframe_t *df_filter(dataframe_t *dataframe, const char *column,
    bool(*filter_func)(void *value))
{
    dataframe_t *df_filter = NULL;
    size_t idx_columns = 0;
    size_t nb_rows = 0;

    if (check_parameters(dataframe, column, &idx_columns) == EXIT_ERROR ||
        !filter_func)
        return NULL;
    nb_rows = count_filtered_rows(dataframe, filter_func, idx_columns);
    df_filter = allocate_new_df(dataframe, nb_rows);
    if (!df_filter)
        return NULL;
    if (transfer_basic_info(dataframe, df_filter, nb_rows) == EXIT_ERROR)
        return NULL;
    if (transfer_filtered_data(dataframe, df_filter,
            filter_func, idx_columns) == EXIT_ERROR)
        return NULL;
    return df_filter;
}
