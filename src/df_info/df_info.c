/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** df_info
*/

#include "dataframe.h"
#include "info.h"

static void print_enum(size_t types)
{
    for (size_t i = 0; handle[i].types != UNDEFINED; ++i) {
        if (handle[i].types == types)
            return handle[i].func();
    }
}

void df_info(dataframe_t *dataframe)
{
    if (!dataframe)
        return;
    printf("%zu columns:\n", dataframe->nb_columns);
    for (size_t i = 0; i != dataframe->nb_columns; ++i) {
        printf("- %s: ", dataframe->column_names[i]);
        print_enum(dataframe->column_types[i]);
    }
}
