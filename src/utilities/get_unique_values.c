/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** get_unique_values.c
*/

#include "dataframe.h"
#include "unique.h"

static int value_exists(void **values, void *value, column_type_t type)
{
    int (*cmp)(void *, void *) = NULL;

    for (int i = 0; unique[i].type != UNDEFINED; i++) {
        if (unique[i].type == type) {
            cmp = unique[i].func;
            break;
        }
    }
    if (!cmp)
        return 0;
    for (int i = 0; values && values[i]; i++) {
        if (cmp(values[i], value))
            return 1;
    }
    return 0;
}

static bool check_args(dataframe_t *dataframe, const char *column, int *idx)
{
    if (!dataframe || !column)
        return false;
    for (size_t i = 0; i < dataframe->nb_columns; i++) {
        if (strcmp(dataframe->column_names[i], column) == 0) {
            *idx = i;
            break;
        }
    }
    if (*idx == -1)
        return false;
    return true;
}

void **df_get_unique_values(dataframe_t *dataframe, const char *column)
{
    int idx = -1;
    void **unique = NULL;
    void *value = NULL;
    size_t count = 0;

    if (!check_args(dataframe, column, &idx))
        return NULL;
    unique = calloc(dataframe->nb_rows + 1, sizeof(void *));
    if (!unique)
        return NULL;
    for (size_t i = 0; i < dataframe->nb_rows; i++) {
        value = dataframe->data[idx][i];
        if (!value_exists(unique, value, dataframe->column_types[idx])) {
            unique[count] = value;
            count++;
            unique[count] = NULL;
        }
    }
    return unique;
}
