/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** basic_ope.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(df_head, basic_head)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *head = df_head(df, 3);
    dataframe_t *bigger =df_head(df, 5);

    cr_assert_eq(head->nb_rows, 3);
    cr_assert_eq(bigger->nb_rows, 3);
    df_free(df);
    df_free(head);
    df_free(bigger);
}

Test(df_head, no_df_head)
{
    dataframe_t *df = NULL;
    dataframe_t *head = df_head(df, 3);

    cr_assert_null(head);
}

Test(df_head, bad_rows_head)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *head = df_head(df, -1);

    cr_assert_null(head);
}

Test(df_tail, basic_tail)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *tail = df_tail(df, 3);
    dataframe_t *bigger = df_tail(df, 5);

    cr_assert_eq(tail->nb_rows, 3);
    cr_assert_eq(bigger->nb_rows, 3);
    df_free(df);
    df_free(tail);
    df_free(bigger);
}

Test(df_tail, no_df_tail)
{
    dataframe_t *df = NULL;
    dataframe_t *tail = df_tail(df, 3);

    cr_assert_null(tail);
}

Test(df_tail, bad_rows_tail)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_t *tail = df_tail(df, -1);

    cr_assert_null(tail);
}

Test(df_shape, basic_shape)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    dataframe_shape_t shape = df_shape(df);

    cr_assert_eq(shape.nb_rows, 3);
    cr_assert_eq(shape.nb_columns, 4);
}

Test(df_info, basic_info, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv("tests/test_file/separator.csv", ";");

    df_info(df);
    cr_assert(true);
}

Test(df_describe, basic_describe, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv("tests/test_file/separator.csv", NULL);

    df_describe(df);
    cr_assert(true);
}
