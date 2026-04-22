/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** types
*/

#include "dataframe.h"

static void set_int_type(dataframe_t *df, long val, size_t i)
{
    if (df->column_types[i] == FLOAT)
        return;
    if (val < 0) {
        df->column_types[i] = INT;
        return;
    }
    if (df->column_types[i] != INT)
        df->column_types[i] = UINT;
}

static bool is_valid_int(char *number, long *val)
{
    char *end = NULL;

    errno = 0;
    *val = strtol(number, &end, 10);
    return (*end == '\0' && errno != ERANGE);
}

static bool is_valid_float(char *number)
{
    char *end = NULL;

    if (!strchr(number, '.'))
        return false;
    errno = 0;
    strtod(number, &end);
    return (*end == '\0' && errno != ERANGE);
}

static void check_int(dataframe_t *df, char *number, size_t i)
{
    long val = 0;

    if (is_valid_int(number, &val)) {
        set_int_type(df, val, i);
        return;
    }
    if (is_valid_float(number)) {
        df->column_types[i] = FLOAT;
        return;
    }
    df->column_types[i] = STRING;
}

static bool check_bool(dataframe_t *df, char *str, size_t i)
{
    if (df->column_types[i] == BOOL || df->column_types[i] == UNDEFINED) {
        if (strcmp(str, "true") == 0 || strcmp(str, "false") == 0) {
            df->column_types[i] = BOOL;
            return true;
        }
        if (strcmp(str, "True") == 0 || strcmp(str, "False") == 0) {
            df->column_types[i] = BOOL;
            return true;
        }
    }
    return false;
}

static bool check_prev_type(dataframe_t *df, size_t i)
{
    return df->column_types[i] == STRING ||
        df->column_types[i] == BOOL;
}

void check_type(dataframe_t *df, char **array)
{
    bool to_check = false;
    bool is_number = false;
    char *end = NULL;

    for (size_t i = 0; array[i] != NULL; ++i) {
        to_check = check_prev_type(df, i);
        is_number = false;
        if (!to_check) {
            end = NULL;
            strtod(array[i], &end);
            is_number = (*end == '\0');
        }
        if (!to_check && is_number) {
            check_int(df, array[i], i);
            continue;
        }
        if (check_bool(df, array[i], i))
            continue;
        df->column_types[i] = STRING;
    }
}
