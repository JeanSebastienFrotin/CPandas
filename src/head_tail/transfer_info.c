/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** transfer_info
*/

#include "dataframe.h"

void free_current_frame(dataframe_t *head)
{
    free(head->column_types);
    if (!head->column_names)
        return;
    for (size_t i = 0; i != head->nb_columns; ++i) {
        if (head->column_names[i])
            free(head->column_names[i]);
    }
    free(head);
}

int transfer_column_types(dataframe_t *df, dataframe_t *head)
{
    head->column_types = malloc(sizeof(column_type_t) * df->nb_columns);
    if (!head->column_types) {
        free(head);
        return EXIT_ERROR;
    }
    for (size_t i = 0; i != df->nb_columns; ++i)
        head->column_types[i] = df->column_types[i];
    return EXIT_SUCCESS;
}

int transfer_column_names(dataframe_t *df, dataframe_t *head)
{
    head->column_names = malloc(sizeof(char *) * df->nb_columns);
    if (!head->column_names) {
        free_current_frame(head);
        return EXIT_ERROR;
    }
    for (size_t i = 0; i != df->nb_columns; ++i) {
        head->column_names[i] = strdup(df->column_names[i]);
        if (!head->column_names[i]) {
            free_current_frame(head);
            return EXIT_ERROR;
        }
    }
    return EXIT_SUCCESS;
}

int transfer_info(dataframe_t *df, dataframe_t *head, int nb_rows)
{
    head->separator = strdup(df->separator);
    if (!head->separator) {
        free(head);
        return EXIT_ERROR;
    }
    head->nb_columns = df->nb_columns;
    head->nb_rows = nb_rows;
    return EXIT_SUCCESS;
}
