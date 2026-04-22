/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** fill_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(fill_by_type, int_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);

    cr_assert_not_null(df);
    cr_assert_not_null(df->data);
    cr_assert_not_null(df->data[0][0]);
    df_free(df);
}

Test(fill_by_type, bool_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/bool.csv", NULL);

    cr_assert_not_null(df);
    cr_assert_eq(df->column_types[0], BOOL);
    df_free(df);
}

Test(fill_by_type, float_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/float.csv", NULL);
    bool found = false;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++)
        if (df->column_types[i] == FLOAT) {
            found = true;
            break;
        }
    cr_assert(found);
    df_free(df);
}

Test(fill_by_type, string_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    bool found = false;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++)
        if (df->column_types[i] == STRING) {
            found = true;
            break;
        }
    cr_assert(found);
    df_free(df);
}

Test(fill_by_type, uint_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    bool found = false;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++)
        if (df->column_types[i] == UINT) {
            found = true;
            break;
        }
    cr_assert(found);
    df_free(df);
}
