/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** check_param_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(check_parameters, valid_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    size_t idx = 0;
    int ret = check_parameters(df, df->column_names[0], &idx);

    cr_assert_not_null(df);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_eq(idx, 0);
    df_free(df);
}

Test(check_parameters, null_df)
{
    size_t idx = 0;
    int ret = check_parameters(NULL, "col", &idx);

    cr_assert_eq(ret, EXIT_ERROR);
}

Test(check_parameters, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    size_t idx = 0;
    int ret = check_parameters(df, NULL, &idx);

    cr_assert_not_null(df);
    cr_assert_eq(ret, EXIT_ERROR);
    df_free(df);
}

Test(check_parameters, empty_column_name)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    size_t idx = 0;
    int ret = check_parameters(df, "", &idx);

    cr_assert_not_null(df);
    cr_assert_eq(ret, EXIT_ERROR);
    df_free(df);
}

Test(check_parameters, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    size_t idx = 0;
    int ret = check_parameters(df, "ghost", &idx);

    cr_assert_not_null(df);
    cr_assert_eq(ret, EXIT_ERROR);
    df_free(df);
}
