/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** call_duplicate
*/

#include "dataframe.h"
#include "duplicate.h"

void duplicate_filtered_data(dataframe_t *df, dataframe_t *head,
    size_t rows[2], size_t col)
{
    for (size_t i = 0; tab[i].type != UNDEFINED; i++) {
        if (df->column_types[col] == tab[i].type)
            return tab[i].func(&head->data[col][rows[1]],
                df->data[col][rows[0]]);
    }
}

void duplicate_tail_data(dataframe_t *df, dataframe_t *tail,
    size_t pos[2], size_t col)
{
    for (size_t i = 0; tab[i].type != UNDEFINED; i++) {
        if (df->column_types[col] == tab[i].type)
            return tab[i].func(&tail->data[col][pos[1]],
                df->data[col][pos[0]]);
    }
}

void duplicate_data(dataframe_t *df, dataframe_t *head,
    size_t row, size_t col)
{
    for (size_t i = 0; tab[i].type != UNDEFINED; i++) {
        if (df->column_types[col] == tab[i].type)
            return tab[i].func(&head->data[col][row], df->data[col][row]);
    }
}
