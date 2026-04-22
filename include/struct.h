/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** struct.h
*/

#ifndef STRUCT_H_
    #define STRUCT_H_

typedef enum {
    BOOL,
    INT,
    UINT,
    FLOAT,
    STRING,
    UNDEFINED
} column_type_t;

typedef struct dataframe_shape_s {
    int nb_rows;
    int nb_columns;
} dataframe_shape_t;

typedef struct {
    size_t nb_rows; // Number of rows in the dataframe
    size_t nb_columns; // Number of columns in the dataframe
    char **column_names; // Array of column names
    column_type_t *column_types; // Array of column types
    void ***data; // 2 D array of data values
    char *separator;
} dataframe_t;

typedef struct group_ctx_s {
    dataframe_t *df;
    const char **to_aggregate;
    int group_col;
} group_t;

#endif
