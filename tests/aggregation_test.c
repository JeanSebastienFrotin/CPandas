/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** aggregation_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static void *agg_sum(void **values, int nb_values)
{
    int *result = malloc(sizeof(int));
    int sum = 0;

    for (int i = 0; i < nb_values; i++)
        sum += *(int *)values[i];
    *result = sum;
    return result;
}

Test(df_groupby, basic_groupby)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    const char *to_agg[] = {"value", NULL};
    dataframe_t *result = df_groupby(df, "group", to_agg, agg_sum);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    df_free(df);
}

Test(df_groupby, null_dataframe)
{
    const char *to_agg[] = {"value", NULL};
    dataframe_t *result = df_groupby(NULL, "group", to_agg, agg_sum);

    cr_assert_null(result);
}

Test(df_groupby, null_aggregate_by)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    const char *to_agg[] = {"value", NULL};
    dataframe_t *result = df_groupby(df, NULL, to_agg, agg_sum);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_groupby, null_to_aggregate)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    dataframe_t *result = df_groupby(df, "group", NULL, agg_sum);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_groupby, null_agg_func)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    const char *to_agg[] = {"value", NULL};
    dataframe_t *result = df_groupby(df, "group", to_agg, NULL);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_groupby, nonexistent_aggregate_by)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    const char *to_agg[] = {"value", NULL};
    dataframe_t *result = df_groupby(df, "ghost", to_agg, agg_sum);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_groupby, nonexistent_to_aggregate)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    const char *to_agg[] = {"ghost_col", NULL};
    dataframe_t *result = df_groupby(df, "group", to_agg, agg_sum);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_groupby, result_has_correct_nb_columns)
{
    dataframe_t *df = df_read_csv("tests/test_file/groupby.csv", NULL);
    const char *to_agg[] = {"value", NULL};
    dataframe_t *result = df_groupby(df, "group", to_agg, agg_sum);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->nb_columns, 2);
    df_free(df);
}
