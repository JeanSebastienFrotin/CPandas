/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** fill_columns.c
*/

#include "dataframe.h"

static bool init_data(dataframe_t *df, size_t i)
{
    column_type_t *type = NULL;

    df->data = malloc(sizeof(void **) * i);
    if (!df->data)
        return false;
    for (size_t j = 0; j != i; j++)
        df->data[j] = NULL;
    type = malloc(sizeof(column_type_t) * i);
    if (!type)
        return false;
    for (size_t j = 0; j != i; j++)
        type[j] = UNDEFINED;
    df->column_types = type;
    return true;
}

static bool fill_name(char **array, dataframe_t *df)
{
    size_t i = 0;
    char **tmp = NULL;

    for (; array[i] != NULL; i++) {
        tmp = realloc(df->column_names, sizeof(char *) * (i + 1));
        if (!tmp)
            return false;
        df->column_names = tmp;
        df->column_names[i] = strdup(array[i]);
        if (!df->column_names[i])
            return false;
    }
    df->nb_columns = i;
    if (!init_data(df, i))
        return false;
    return true;
}

static char **get_header(FILE *fd, const char *sep)
{
    char *line = NULL;
    size_t len = 0;
    char **array = NULL;
    ssize_t read = getline(&line, &len, fd);

    if (read == -1) {
        free(line);
        return NULL;
    }
    cut_new_line(line, read);
    array = my_str_to_word_array(line, sep);
    free(line);
    return array;
}

bool fill_columns(dataframe_t *df, FILE *fd, const char *sep)
{
    char **array = get_header(fd, sep);

    if (!array)
        return false;
    df->column_names = NULL;
    if (!fill_name(array, df)) {
        free_array(array);
        return false;
    }
    free_array(array);
    return true;
}
