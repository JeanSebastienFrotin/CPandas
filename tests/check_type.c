/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** check_type.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(check_type, bool_true_variants)
{
    dataframe_t *df = df_read_csv("tests/test_file/bool.csv", NULL);

    cr_assert_not_null(df);
    cr_assert_eq(df->column_types[0], BOOL);
    df_free(df);
}

Test(check_type, negative_int_gives_int_type)
{
    dataframe_t *df = df_read_csv("tests/test_file/negative.csv", NULL);
    bool found = false;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++)
        if (df->column_types[i] == INT) {
            found = true;
            break;
        }
    cr_assert(found);
    df_free(df);
}

Test(check_type, float_already_set_stays)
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

Test(check_type, string_column_stays_string)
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
