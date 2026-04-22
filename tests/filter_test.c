/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** filter_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static bool filter_positive(void *value)
{
    return *(int *)value > 0;
}

static bool filter_all_true(void *value)
{
    (void)value;
    return true;
}

static bool filter_all_false(void *value)
{
    (void)value;
    return false;
}

Test(df_filter, basic_filter)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = NULL;
    dataframe_t *filtered = NULL;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++) {
        if (df->column_types[i] == INT || df->column_types[i] == UINT) {
            col = df->column_names[i];
            break;
        }
    }
    filtered = df_filter(df, col, filter_positive);
    cr_assert_not_null(col);
    cr_assert_not_null(filtered);
    df_free(df);
    df_free(filtered);
}

Test(df_filter, filter_all_false_gives_zero_rows)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = df->column_names[0];
    dataframe_t *filtered = df_filter(df, col, filter_all_false);

    cr_assert_not_null(df);
    cr_assert_not_null(filtered);
    cr_assert_eq(filtered->nb_rows, 0);
    df_free(df);
    df_free(filtered);
}

Test(df_filter, filter_all_true_keeps_all_rows)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = df->column_names[0];
    dataframe_t *filtered = df_filter(df, col, filter_all_true);

    cr_assert_not_null(df);
    cr_assert_not_null(filtered);
    cr_assert_eq(filtered->nb_rows, df->nb_rows);
    df_free(filtered);
    df_free(df);
}

Test(df_filter, null_dataframe)
{
    dataframe_t *filtered = df_filter(NULL, "col", filter_positive);

    cr_assert_null(filtered);
}

Test(df_filter, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *filtered = df_filter(df, NULL, filter_positive);

    cr_assert_not_null(df);
    cr_assert_null(filtered);
    df_free(df);
}

Test(df_filter, empty_column_name)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *filtered = df_filter(df, "", filter_positive);

    cr_assert_not_null(df);
    cr_assert_null(filtered);
    df_free(df);
}

Test(df_filter, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *filtered = df_filter(df, "does_not_exist", filter_positive);

    cr_assert_not_null(df);
    cr_assert_null(filtered);
    df_free(df);
}

Test(df_filter, null_filter_func)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *filtered = df_filter(df, df->column_names[0], NULL);

    cr_assert_not_null(df);
    cr_assert_null(filtered);
    df_free(df);
}
