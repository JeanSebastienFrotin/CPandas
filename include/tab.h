/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** tab
*/

#include "dataframe.h"

#ifndef TAB_H_
    #define TAB_H_

typedef struct tab_s {
    size_t type;
    bool (*func)(void **column, const char *array);
} tab_t;

const tab_t tab[] = {
    {BOOL, fill_bool},
    {INT, fill_int},
    {UINT, fill_uint},
    {FLOAT, fill_float},
    {STRING, fill_string},
    {UNDEFINED, NULL}
};

#endif /* !TAB_H_ */
