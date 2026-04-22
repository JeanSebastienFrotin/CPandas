/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_write_csv
*/

#include "dataframe.h"
#include "write.h"

static void print_column(dataframe_t *df, FILE *stream)
{
    for (size_t i = 0; i < df->nb_columns; ++i) {
        fprintf(stream, "%s", df->column_names[i]);
        if (i < df->nb_columns - 1)
            fprintf(stream, "%s", df->separator);
    }
    fprintf(stream, "\n");
}

static void print_rows(dataframe_t *df, FILE *stream, void *data, size_t j)
{
    for (size_t i = 0; handle[i].types != UNDEFINED; ++i) {
        if (df->column_types[j] == handle[i].types)
            return handle[i].func(data, df, stream, j);
    }
}

static void print_body(dataframe_t *df, FILE *stream)
{
    for (size_t i = 0; i != df->nb_rows; ++i) {
        for (size_t j = 0; j != df->nb_columns; ++j)
            print_rows(df, stream, df->data[j][i], j);
        fprintf(stream, "\n");
    }
}

int df_write_csv(dataframe_t *dataframe, const char *filename)
{
    FILE *stream = fopen(filename, "w+");

    if (!stream) {
        perror(filename);
        return EXIT_ERROR;
    }
    if (!dataframe) {
        dprintf(2, "Dataframe is not valid.\n");
        fclose(stream);
        return EXIT_ERROR;
    }
    print_column(dataframe, stream);
    print_body(dataframe, stream);
    fclose(stream);
    return EXIT_SUCCESS;
}
