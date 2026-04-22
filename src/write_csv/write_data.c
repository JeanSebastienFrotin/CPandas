/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** write_data
*/

#include "dataframe.h"

void print_bool(void *data, UNUSED dataframe_t *df, FILE *stream,
    UNUSED size_t j)
{
    bool value = *(bool *)data;

    if (j < df->nb_columns - 1) {
        if (value)
            fprintf(stream, "true%s", df->separator);
        else
            fprintf(stream, "false%s", df->separator);
        return;
    }
    if (value)
        fprintf(stream, "true");
    else
        fprintf(stream, "false");
}

void print_int(void *data, dataframe_t *df, FILE *stream, size_t j)
{
    int nb = *(int *)data;

    if (j < df->nb_columns - 1)
        fprintf(stream, "%d%s", nb, df->separator);
    else
        fprintf(stream, "%d", nb);
}

void print_uint(void *data, dataframe_t *df, FILE *stream, size_t j)
{
    unsigned int nb = *(int *)data;

    if (j < df->nb_columns - 1)
        fprintf(stream, "%u%s", nb, df->separator);
    else
        fprintf(stream, "%u", nb);
}

void print_float(void *data, dataframe_t *df, FILE *stream, size_t j)
{
    float nb = *(float *)data;

    if (j < df->nb_columns - 1)
        fprintf(stream, "%.2f%s", nb, df->separator);
    else
        fprintf(stream, "%.2f", nb);
}

void print_string(void *data, dataframe_t *df, FILE *stream, size_t j)
{
    char *str = (char *)data;

    if (j < df->nb_columns - 1)
        fprintf(stream, "%s%s", str, df->separator);
    else
        fprintf(stream, "%s", str);
}
