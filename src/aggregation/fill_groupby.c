/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** fill_groupby.c
*/

#include "dataframe.h"

int get_column_index(dataframe_t *df, const char *name)
{
    for (size_t i = 0; i < df->nb_columns; i++) {
        if (strcmp(df->column_names[i], name) == 0)
            return i;
    }
    return -1;
}

static void **collect_values(group_t *group, int col,
    void *group_value, int *count)
{
    void **values = malloc(sizeof(void *) * group->df->nb_rows);
    int k = 0;

    for (size_t i = 0; i < group->df->nb_rows; i++) {
        if (strcmp(group->df->data[group->group_col][i], group_value) == 0) {
            values[k] = group->df->data[col][i];
            k++;
        }
    }
    *count = k;
    return values;
}

void fill_group_rows(dataframe_t *res, group_t *group,
    void **unique, void *(*agg_func)(void **, int))
{
    int col;
    int count;
    void **values;

    for (size_t i = 0; i < res->nb_rows; i++) {
        res->data[0][i] = unique[i];
        for (size_t j = 0; j < res->nb_columns - 1; j++) {
            col = get_column_index(group->df, group->to_aggregate[j]);
            values = collect_values(group, col, unique[i], &count);
            res->data[j + 1][i] = agg_func(values, count);
            free(values);
        }
    }
}

void fill_aggregate_columns(dataframe_t *res,
    dataframe_t *df, const char **to_aggregate, int nb_aggr)
{
    int col;

    for (int i = 0; i < nb_aggr; i++) {
        col = get_column_index(df, to_aggregate[i]);
        res->column_names[i + 1] = strdup(to_aggregate[i]);
        res->column_types[i + 1] = df->column_types[col];
    }
}
