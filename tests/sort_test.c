/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** sort_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static bool sort_asc_int(void *a, void *b)
{
    return *(int *)a > *(int *)b;
}

static bool sort_desc_int(void *a, void *b)
{
    return *(int *)a < *(int *)b;
}

Test(df_sort, basic_sort_asc)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = NULL;
    dataframe_t *sorted = NULL;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++) {
        if (df->column_types[i] == INT || df->column_types[i] == UINT) {
            col = df->column_names[i];
            break;
        }
    }
    cr_assert_not_null(col);
    sorted = df_sort(df, col, sort_asc_int);
    cr_assert_not_null(sorted);
    cr_assert_eq(sorted->nb_rows, df->nb_rows);
    df_free(df);
    df_free(sorted);
}

Test(df_sort, basic_sort_desc)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = NULL;
    dataframe_t *sorted = NULL;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++) {
        if (df->column_types[i] == INT || df->column_types[i] == UINT) {
            col = df->column_names[i];
            break;
        }
    }
    cr_assert_not_null(col);
    sorted = df_sort(df, col, sort_desc_int);
    cr_assert_not_null(sorted);
    cr_assert_eq(sorted->nb_rows, df->nb_rows);
    df_free(df);
    df_free(sorted);
}

Test(df_sort, null_dataframe)
{
    dataframe_t *sorted = df_sort(NULL, "col", sort_asc_int);

    cr_assert_null(sorted);
}

Test(df_sort, null_sort_func)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *sorted = df_sort(df, df->column_names[0], NULL);

    cr_assert_not_null(df);
    cr_assert_null(sorted);
    df_free(df);
}

Test(df_sort, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *sorted = df_sort(df, "ghost_column", sort_asc_int);

    cr_assert_not_null(df);
    cr_assert_null(sorted);
    df_free(df);
}

Test(df_sort, sort_preserves_column_count)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = NULL;
    dataframe_t *sorted = NULL;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++) {
        if (df->column_types[i] == INT || df->column_types[i] == UINT) {
            col = df->column_names[i];
            break;
        }
    }
    cr_assert_not_null(col);
    sorted = df_sort(df, col, sort_asc_int);
    cr_assert_not_null(sorted);
    cr_assert_eq(sorted->nb_columns, df->nb_columns);
    df_free(df);
    df_free(sorted);
}
