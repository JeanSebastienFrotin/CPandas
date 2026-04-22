/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** read_write.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(df_read_csv, basic_csv)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);

    cr_assert_not_null(df);
    cr_assert_eq(df->nb_rows, 3);
    cr_assert_eq(df->nb_columns, 4);
    cr_assert_str_eq(df->column_names[0], "name");
    cr_assert_eq(df->column_types[0], STRING);
    cr_assert_eq(df->column_types[1], INT);
    cr_assert_eq(df->column_types[2], FLOAT);
    cr_assert_eq(df->column_types[3], BOOL);
    cr_assert_eq(*(unsigned int *)df->data[1][0], 25);
}

Test(df_read_csv, custom_separator)
{
    dataframe_t *df = df_read_csv("./tests/test_file/separator.csv", ";");

    cr_assert_not_null(df);
    cr_assert_eq(df->nb_columns, 2);
    cr_assert_eq(*(unsigned int *)df->data[1][0], 25);
}

Test(check_type, string_detection)
{
    dataframe_t df = {0};
    column_type_t types[1] = {UNDEFINED};
    char *array[] = {"hello", NULL};

    df.column_types = types;
    check_type(&df, array);
    cr_assert_eq(df.column_types[0], STRING);
}

Test(df_read_csv, invalid_file)
{
    dataframe_t *df = df_read_csv("biuhih.csv", NULL);

    cr_assert_null(df);
}

Test(check_type, int_detection)
{
    dataframe_t df = {0};
    column_type_t types[1] = {UNDEFINED};
    char *array[] = {"-42", NULL};

    df.column_types = types;
    check_type(&df, array);
    cr_assert_eq(df.column_types[0], INT);
}

Test(df_read_csv, basic_read)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    cr_assert_not_null(df);
    cr_assert_eq(df->nb_columns, 4);
    cr_assert_eq(df->nb_rows, 3);
    df_free(df);
}

Test(df_read_csv, with_separator)
{
    dataframe_t *df = df_read_csv("tests/test_file/separator.csv", ";");
    cr_assert_not_null(df);
    df_free(df);
}

Test(df_read_csv, null_filename, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv(NULL, NULL);
    cr_assert_null(df);
}

Test(df_read_csv, invalid_filename, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv("tests/test_file/nonexistent.csv", NULL);
    cr_assert_null(df);
}

Test(df_read_csv, empty_separator)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", "");
    cr_assert_not_null(df);
    df_free(df);
}
