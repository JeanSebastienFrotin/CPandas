/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** df_apply.c
*/

#include "dataframe.h"

static int apply_on_data(dataframe_t *df, void *(*apply_func)(void *value),
    size_t col)
{
    void *old_value = NULL;
    void *new_value = NULL;

    for (size_t i = 0; i != df->nb_rows; i++) {
        old_value = df->data[col][i];
        new_value = apply_func(old_value);
        if (!new_value)
            return EXIT_ERROR;
        df->data[col][i] = new_value;
        free(old_value);
    }
    return EXIT_SUCCESS;
}

dataframe_t *df_apply(dataframe_t *dataframe, const char *column,
    void *(*apply_func)(void *value))
{
    size_t idx_col = 0;
    dataframe_t *new_df = calloc(1, sizeof(dataframe_t));

    if (check_parameters(dataframe, column, &idx_col) == EXIT_ERROR ||
        !apply_func)
        return NULL;
    if (transfer_info(dataframe, new_df, dataframe->nb_rows) == EXIT_ERROR)
        return NULL;
    if (transfer_column_types(dataframe, new_df) == EXIT_ERROR)
        return NULL;
    if (transfer_column_names(dataframe, new_df) == EXIT_ERROR)
        return NULL;
    if (transfer_data(dataframe, new_df, dataframe->nb_rows) == EXIT_ERROR)
        return NULL;
    apply_on_data(new_df, apply_func, idx_col);
    return new_df;
}
