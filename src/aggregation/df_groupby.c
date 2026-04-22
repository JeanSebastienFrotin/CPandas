/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** df_groupby.c
*/

#include "dataframe.h"

static int count_unique(void **values)
{
    int i = 0;

    while (values[i])
        i++;
    return i;
}

static bool does_match(dataframe_t *df, int j, const char **to_aggregate)
{
    for (size_t i = 0; i < df->nb_columns; i++) {
        if (strcmp(df->column_names[i], to_aggregate[j]) == 0)
            return true;
    }
    return false;
}

static int check_to_aggregate(const char **to_aggregate, dataframe_t *df)
{
    int j = 0;

    for (; to_aggregate[j] != NULL; j++) {
        if (!does_match(df, j, to_aggregate))
            return -1;
    }
    return j;
}

static int transfer_groupby_data(dataframe_t *res)
{
    res->data = malloc(sizeof(void **) * res->nb_columns);
    if (!res->data)
        return EXIT_ERROR;
    for (size_t i = 0; i < res->nb_columns; i++) {
        res->data[i] = malloc(sizeof(void *) * res->nb_rows);
        if (!res->data[i])
            return EXIT_ERROR;
    }
    return EXIT_SUCCESS;
}

static int init_result_structure(dataframe_t *res,
    dataframe_t *df, const char *aggregate_by, int nb_aggr)
{
    int group_col = get_column_index(df, aggregate_by);

    res->nb_columns = nb_aggr + 1;
    res->separator = strdup(df->separator);
    res->column_names = malloc(sizeof(char *) * res->nb_columns);
    res->column_types = malloc(sizeof(column_type_t) * res->nb_columns);
    if (!res->separator || !res->column_names || !res->column_types)
        return -1;
    res->column_names[0] = strdup(aggregate_by);
    res->column_types[0] = df->column_types[group_col];
    return group_col;
}

static int init_group(group_t *group, dataframe_t *df,
    const char *aggregate_by, const char **to_aggregate)
{
    int nb_aggr;

    group->df = df;
    group->group_col = get_column_index(df, aggregate_by);
    group->to_aggregate = to_aggregate;
    nb_aggr = check_to_aggregate(to_aggregate, df);
    if (group->group_col == -1 || nb_aggr == -1)
        return -1;
    return nb_aggr;
}

dataframe_t *df_groupby(dataframe_t *df, const char *aggregate_by,
    const char **to_aggregate,
    void *(*agg_func)(void **values, int nb_values))
{
    dataframe_t *res = calloc(1, sizeof(dataframe_t));
    group_t group;
    void **unique;
    int nb_unique;
    int nb_aggr;

    if (!df || !aggregate_by || !to_aggregate || !agg_func)
        return NULL;
    nb_aggr = init_group(&group, df, aggregate_by, to_aggregate);
    if (nb_aggr == -1)
        return NULL;
    unique = df_get_unique_values(df, aggregate_by);
    nb_unique = count_unique(unique);
    res->nb_rows = nb_unique;
    init_result_structure(res, df, aggregate_by, nb_aggr);
    fill_aggregate_columns(res, df, to_aggregate, nb_aggr);
    if (transfer_groupby_data(res) == EXIT_ERROR)
        return NULL;
    fill_group_rows(res, &group, unique, agg_func);
    return res;
}
