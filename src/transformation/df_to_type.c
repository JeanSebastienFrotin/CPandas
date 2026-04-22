/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** to_type
*/

#include "dataframe.h"
#include "to_type.h"

static int transfer_all_data(dataframe_t *df, dataframe_t **new_df,
    size_t *idx_col, const char *column)
{
    if (check_parameters(df, column, idx_col) == EXIT_ERROR)
        return EXIT_ERROR;
    if (transfer_info(df, *new_df, df->nb_rows) == EXIT_ERROR)
        return EXIT_ERROR;
    if (transfer_column_types(df, *new_df) == EXIT_ERROR)
        return EXIT_ERROR;
    if (transfer_column_names(df, *new_df) == EXIT_ERROR)
        return EXIT_ERROR;
    if (transfer_data(df, *new_df, df->nb_rows) == EXIT_ERROR)
        return EXIT_ERROR;
    return EXIT_SUCCESS;
}

static int cast_column(void **data, column_type_t curr_type,
    column_type_t downcast, bool reverse)
{
    for (size_t i = 0; handle[i].type != UNDEFINED; ++i) {
        if (handle[i].type == curr_type && handle[i].downcast == downcast)
            return handle[i].func(data, reverse);
    }
    if (reverse)
        return EXIT_ERROR;
    return cast_column(data, downcast, curr_type, true);
}

static int to_type(dataframe_t *new_df, size_t idx_col,
    column_type_t downcast)
{
    for (size_t i = 0; i != new_df->nb_rows; ++i) {
        if (cast_column(&new_df->data[idx_col][i],
                new_df->column_types[idx_col], downcast,
                false) == EXIT_ERROR)
            return EXIT_ERROR;
    }
    return EXIT_SUCCESS;
}

dataframe_t *df_to_type(dataframe_t *dataframe,
    const char *column, column_type_t downcast)
{
    dataframe_t *new_df = calloc(1, sizeof(dataframe_t));
    size_t idx_col = 0;

    if (!new_df || transfer_all_data(dataframe, &new_df,
            &idx_col, column) == EXIT_ERROR)
        return NULL;
    if (new_df->column_types[idx_col] == downcast)
        return new_df;
    if ((downcast != INT && downcast != BOOL &&
            downcast != UINT && downcast != STRING &&
            downcast != FLOAT) || downcast == UNDEFINED)
        return NULL;
    if (to_type(new_df, idx_col, downcast) == EXIT_ERROR)
        return NULL;
    new_df->column_types[idx_col] = downcast;
    return new_df;
}
