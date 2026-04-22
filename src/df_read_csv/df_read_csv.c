/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_read_csv.c
*/

#include "dataframe.h"
#include "tab.h"

static void check_all(dataframe_t *dataframe, FILE *fd)
{
    if (dataframe)
        free(dataframe);
    if (fd)
        fclose(fd);
    if (!dataframe)
        perror("malloc");
    if (!fd)
        perror("fopen");
}

static bool fill_by_type(dataframe_t *df, const char *array,
    size_t index, size_t j)
{
    for (size_t i = 0; tab[i].type != UNDEFINED; i++) {
        if (df->column_types[index] == tab[i].type)
            return tab[i].func(&df->data[index][j], array);
    }
    return true;
}

static bool fill_line(dataframe_t *df, char **array, size_t row)
{
    void **tmp = NULL;

    for (size_t col = 0; array[col] && col < df->nb_columns; col++) {
        tmp = realloc(df->data[col], sizeof(void *) * (row + 1));
        if (!tmp)
            return false;
        df->data[col] = tmp;
        if (!fill_by_type(df, array[col], col, row))
            return false;
    }
    return true;
}

static bool init_type(dataframe_t *df, FILE *fd)
{
    char *line = NULL;
    size_t len = 0;
    char **array = NULL;
    ssize_t read = getline(&line, &len, fd);

    while (read != -1) {
        cut_new_line(line, read);
        array = my_str_to_word_array(line, df->separator);
        if (!array) {
            free(line);
            return false;
        }
        check_type(df, array);
        free_array(array);
        read = getline(&line, &len, fd);
    }
    rewind(fd);
    read = getline(&line, &len, fd);
    free(line);
    return true;
}

static bool process_line(dataframe_t *df, char *line,
    size_t row, ssize_t read)
{
    char **array = NULL;

    cut_new_line(line, read);
    array = my_str_to_word_array(line, df->separator);
    if (!array)
        return false;
    if (!fill_line(df, array, row)) {
        free_array(array);
        return false;
    }
    free_array(array);
    return true;
}

static bool fill_body(dataframe_t *df, FILE *fd)
{
    char *line = NULL;
    size_t len = 0;
    size_t row = 0;
    ssize_t read = 0;

    if (!init_type(df, fd))
        return false;
    read = getline(&line, &len, fd);
    while (read != -1) {
        if (!process_line(df, line, row, read)) {
            free(line);
            return false;
        }
        read = getline(&line, &len, fd);
        row++;
    }
    free(line);
    df->nb_rows = row;
    return true;
}

static bool fill_sep(dataframe_t *df, const char *separator)
{
    if (!separator || !separator[0]) {
        df->separator = strdup(",");
        if (!df->separator)
            return false;
        return true;
    }
    df->separator = strdup(separator);
    if (!df->separator)
        return false;
    return true;
}

dataframe_t *df_read_csv(const char *filename, const char *separator)
{
    dataframe_t *df = calloc(1, sizeof(dataframe_t));
    FILE *fd = fopen(filename, "r");

    if (!df || !fd) {
        check_all(df, fd);
        return NULL;
    }
    if (!fill_sep(df, separator) ||
        !fill_columns(df, fd, df->separator)) {
        free(df);
        fclose(fd);
        return NULL;
    }
    if (!fill_body(df, fd)) {
        free_head(df);
        fclose(fd);
        return NULL;
    }
    fclose(fd);
    return df;
}
