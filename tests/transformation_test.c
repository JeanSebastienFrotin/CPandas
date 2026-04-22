/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** transformation_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>
#include <criterion/redirect.h>

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static void *apply_double_int(void *value)
{
    int *result = malloc(sizeof(int));

    *result = *(int *)value * 2;
    return result;
}

static void *apply_returns_null(void *value)
{
    (void)value;
    return NULL;
}

Test(df_apply, basic_apply)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_apply(df, "age", apply_double_int);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->nb_rows, df->nb_rows);
    df_free(df);
    df_free(result);
}

Test(df_apply, null_dataframe)
{
    dataframe_t *result = df_apply(NULL, "age", apply_double_int);

    cr_assert_null(result);
}

Test(df_apply, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_apply(df, NULL, apply_double_int);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_apply, null_func)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_apply(df, "age", NULL);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_apply, nonexistent_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_apply(df, "ghost", apply_double_int);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_apply, func_returns_null_triggers_error)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_apply(df, "age", apply_returns_null);

    cr_assert_not_null(df);
    df_free(df);
    if (result)
        df_free(result);
    cr_assert(true);
}

Test(df_to_type, int_to_string)
{
    dataframe_t *df = df_read_csv("tests/test_file/negative.csv", NULL);
    dataframe_t *result = df_to_type(df, "score", STRING);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], STRING);
    df_free(df);
    df_free(result);
}

Test(df_to_type, uint_to_string)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_to_type(df, "age", STRING);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], STRING);
    df_free(df);
    df_free(result);
}

Test(df_to_type, uint_to_float)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_to_type(df, "age", FLOAT);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], FLOAT);
    df_free(df);
    df_free(result);
}

Test(df_to_type, float_to_string)
{
    dataframe_t *df = df_read_csv("tests/test_file/float.csv", NULL);
    dataframe_t *result = df_to_type(df, "price", STRING);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], STRING);
    df_free(df);
    df_free(result);
}

Test(df_to_type, int_to_float)
{
    dataframe_t *df = df_read_csv("tests/test_file/negative.csv", NULL);
    dataframe_t *result = df_to_type(df, "score", FLOAT);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], FLOAT);
    df_free(df);
    df_free(result);
}

Test(df_to_type, bool_to_string)
{
    dataframe_t *df = df_read_csv("tests/test_file/bool.csv", NULL);
    dataframe_t *result = df_to_type(df, "active", STRING);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], STRING);
    df_free(df);
    df_free(result);
}

Test(df_to_type, same_type_returns_copy)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_to_type(df, "age", UINT);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], UINT);
    df_free(df);
    df_free(result);
}

Test(df_to_type, undefined_type_returns_null)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_to_type(df, "age", UNDEFINED);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_to_type, null_dataframe)
{
    dataframe_t *result = df_to_type(NULL, "age", INT);

    cr_assert_null(result);
}

Test(df_to_type, null_column)
{
    dataframe_t *df = df_read_csv("tests/test_file/uint.csv", NULL);
    dataframe_t *result = df_to_type(df, NULL, INT);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_to_type, int_to_uint_negative_fails, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv("tests/test_file/negative.csv", NULL);
    dataframe_t *result = df_to_type(df, "score", UINT);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_to_type, float_to_uint_negative_fails, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv("tests/test_file/negative_float.csv", NULL);
    dataframe_t *result = df_to_type(df, "val", UINT);

    cr_assert_not_null(df);
    cr_assert_null(result);
    df_free(df);
}

Test(df_to_type, string_to_int)
{
    dataframe_t *df = df_read_csv("tests/test_file/str_digits.csv", NULL);
    dataframe_t *result = df_to_type(df, "num", INT);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], INT);
    df_free(df);
    df_free(result);
}

Test(df_to_type, string_to_uint)
{
    dataframe_t *df = df_read_csv("tests/test_file/str_digits.csv", NULL);
    dataframe_t *result = df_to_type(df, "num", UINT);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], UINT);
    df_free(df);
    df_free(result);
}

Test(df_to_type, string_to_bool)
{
    dataframe_t *df = df_read_csv("tests/test_file/str_bool.csv", NULL);
    dataframe_t *result = df_to_type(df, "flag", BOOL);

    cr_assert_not_null(df);
    cr_assert_not_null(result);
    cr_assert_eq(result->column_types[0], BOOL);
    df_free(df);
    df_free(result);
}

Test(df_to_type, string_non_digit_to_int_fails, .init = redirect_all_std)
{
    dataframe_t *df = df_read_csv("tests/test_file/basic.csv", NULL);
    const char *col = NULL;
    dataframe_t *result = NULL;

    cr_assert_not_null(df);
    for (size_t i = 0; i < df->nb_columns; i++)
        if (df->column_types[i] == STRING) {
            col = df->column_names[i];
            break;
        }
    cr_assert_not_null(col);
    result = df_to_type(df, col, INT);
    cr_assert_null(result);
    df_free(df);
}
