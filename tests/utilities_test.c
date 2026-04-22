/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** utilities_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(df_get_value, valid_access)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void *val = df_get_value(df, 0, "age");

    cr_assert_not_null(df);
    cr_assert_not_null(val);
    df_free(df);
}

Test(df_get_value, null_dataframe)
{
    void *val = df_get_value(NULL, 0, "age");

    cr_assert_null(val);
}

Test(df_get_value, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void *val = df_get_value(df, 0, NULL);

    cr_assert_not_null(df);
    cr_assert_null(val);
    df_free(df);
}

Test(df_get_value, negative_row)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void *val = df_get_value(df, -1, "age");

    cr_assert_not_null(df);
    cr_assert_null(val);
    df_free(df);
}

Test(df_get_value, row_out_of_bounds)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void *val = df_get_value(df, 999, "age");

    cr_assert_not_null(df);
    cr_assert_null(val);
    df_free(df);
}

Test(df_get_value, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void *val = df_get_value(df, 0, "ghost");

    cr_assert_not_null(df);
    cr_assert_null(val);
    df_free(df);
}

Test(df_get_values, valid_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void **vals = df_get_values(df, "age");

    cr_assert_not_null(df);
    cr_assert_not_null(vals);
    cr_assert_null(vals[df->nb_rows]);
    free(vals);
    df_free(df);
}

Test(df_get_values, null_dataframe)
{
    void **vals = df_get_values(NULL, "age");

    cr_assert_null(vals);
}

Test(df_get_values, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void **vals = df_get_values(df, NULL);

    cr_assert_not_null(df);
    cr_assert_null(vals);
    df_free(df);
}

Test(df_get_values, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void **vals = df_get_values(df, "ghost");

    cr_assert_not_null(df);
    cr_assert_null(vals);
    df_free(df);
}

Test(df_get_unique_values, unique_int)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void **u = df_get_unique_values(df, "age");

    cr_assert_not_null(df);
    cr_assert_not_null(u);
    free(u);
    df_free(df);
}

Test(df_get_unique_values, unique_string)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = NULL;
    void **u = NULL;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++)
        if (df->column_types[i] == STRING) {
            col = df->column_names[i];
            break;
        }
    cr_assert_not_null(col);
    u = df_get_unique_values(df, col);
    cr_assert_not_null(u);
    free(u);
    df_free(df);
}

Test(df_get_unique_values, unique_bool)
{
    dataframe_t *df = df_read_csv("tests/test_file/bool.csv", NULL);
    void **u = df_get_unique_values(df, "active");

    cr_assert_not_null(df);
    cr_assert_not_null(u);
    free(u);
    df_free(df);
}

Test(df_get_unique_values, unique_float)
{
    dataframe_t *df = df_read_csv("tests/test_file/float.csv", NULL);
    void **u = df_get_unique_values(df, "price");

    cr_assert_not_null(df);
    cr_assert_not_null(u);
    free(u);
    df_free(df);
}

Test(df_get_unique_values, null_dataframe)
{
    void **u = df_get_unique_values(NULL, "age");

    cr_assert_null(u);
}

Test(df_get_unique_values, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void **u = df_get_unique_values(df, NULL);

    cr_assert_not_null(df);
    cr_assert_null(u);
    df_free(df);
}

Test(df_get_unique_values, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    void **u = df_get_unique_values(df, "ghost");

    cr_assert_not_null(df);
    cr_assert_null(u);
    df_free(df);
}

Test(cmp_values, cmp_int_equal)
{
    int a = 42;
    int b = 42;

    cr_assert_eq(cmp_int(&a, &b), 1);
}

Test(cmp_values, cmp_int_different)
{
    int a = 1;
    int b = 2;

    cr_assert_eq(cmp_int(&a, &b), 0);
}

Test(cmp_values, cmp_uint_equal)
{
    unsigned int a = 7;
    unsigned int b = 7;

    cr_assert_eq(cmp_uint(&a, &b), 1);
}

Test(cmp_values, cmp_uint_different)
{
    unsigned int a = 1;
    unsigned int b = 2;

    cr_assert_eq(cmp_uint(&a, &b), 0);
}

Test(cmp_values, cmp_float_equal)
{
    float a = 3.14f;
    float b = 3.14f;

    cr_assert_eq(cmp_float(&a, &b), 1);
}

Test(cmp_values, cmp_float_different)
{
    float a = 1.0f;
    float b = 2.0f;

    cr_assert_eq(cmp_float(&a, &b), 0);
}

Test(cmp_values, cmp_bool_equal)
{
    bool a = true;
    bool b = true;

    cr_assert_eq(cmp_bool(&a, &b), 1);
}

Test(cmp_values, cmp_bool_different)
{
    bool a = true;
    bool b = false;

    cr_assert_eq(cmp_bool(&a, &b), 0);
}

Test(cmp_values, cmp_string_equal)
{
    char a[] = "hello";
    char b[] = "hello";

    cr_assert_eq(cmp_string(a, b), 1);
}

Test(cmp_values, cmp_string_different)
{
    char a[] = "hello";
    char b[] = "world";

    cr_assert_eq(cmp_string(a, b), 0);
}
