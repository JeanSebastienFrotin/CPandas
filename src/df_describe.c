/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** df_describe.c
*/

#include "dataframe.h"

static double get_value(dataframe_t *df, size_t col, size_t row)
{
    if (df->column_types[col] == INT)
        return (double)(*(int *)df->data[col][row]);
    if (df->column_types[col] == FLOAT)
        return (double)(*(float *)df->data[col][row]);
    if (df->column_types[col] == UINT)
        return (double)(*(int *)df->data[col][row]);
    return 0;
}

static void print_min_max(dataframe_t *df, size_t idx)
{
    double value = get_value(df, idx, 0);
    double min = value;
    double max = value;

    for (size_t i = 1; i < df->nb_rows; i++) {
        value = get_value(df, idx, i);
        if (value < min)
            min = value;
        if (value > max)
            max = value;
    }
    printf("Min: %.2f\nMax: %.2f\n", min, max);
    return;
}

static void get_column_info(dataframe_t *df, size_t idx, size_t count)
{
    double total = 0;
    double value = 0;
    double mean = 0;
    double variance = 0;

    if (count > 0)
        printf("\n");
    printf("Column: %s\nCount: %zu\n", df->column_names[idx], df->nb_rows);
    for (size_t i = 0; i < df->nb_rows; i++) {
        value = get_value(df, idx, i);
        total += value;
    }
    mean = total / df->nb_rows;
    for (size_t i = 0; i < df->nb_rows; i++) {
        value = get_value(df, idx, i);
        variance += (value - mean) * (value - mean);
    }
    printf("Mean: %.2f\n", mean);
    printf("Std: %.2f\n", sqrt(variance / df->nb_rows));
    print_min_max(df, idx);
}

void df_describe(dataframe_t *dataframe)
{
    size_t count = 0;

    for (size_t idx = 0; idx != dataframe->nb_columns; idx++) {
        if (dataframe->column_types[idx] != INT &&
            dataframe->column_types[idx] != UINT &&
            dataframe->column_types[idx] != FLOAT)
            continue;
        get_column_info(dataframe, idx, count);
        count++;
    }
    return;
}
