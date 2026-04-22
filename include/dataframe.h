/*
** EPITECH PROJECT, 2026
** cuddle
** File description:
** dataframe.h
*/

#ifndef DATAFRAME_H_
    #define DATAFRAME_H_

    #include <ctype.h>
    #include <stddef.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdbool.h>
    #include <string.h>
    #include <math.h>
    #include <errno.h>
    #include "struct.h"

    #define EXIT_SUCCESS 0
    #define EXIT_ERROR 84
    #define INIT tab[0]
    #define LEN tab[1]
    #define IDX tab[2]
    #define UNUSED __attribute__((unused))
    #define MATCH 0

//lib cuddle
dataframe_t *df_read_csv(const char *filename, const char *separator);
int df_write_csv(dataframe_t *dataframe, const char *filename);
dataframe_shape_t df_shape(dataframe_t *dataframe);
dataframe_t *df_head(dataframe_t *dataframe, int nb_rows);
dataframe_t *df_tail(dataframe_t *dataframe, int nb_rows);
void df_info(dataframe_t *dataframe);
void df_describe(dataframe_t *dataframe);
void *df_get_value(dataframe_t *dataframe, int row, const char *column);
void **df_get_values(dataframe_t *dataframe, const char *column);
void **df_get_unique_values(dataframe_t *dataframe, const char *column);
dataframe_t *df_filter(dataframe_t *dataframe, const char *column,
    bool(*filter_func)(void *value));
void df_free(dataframe_t *dataframe);
dataframe_t *df_sort(dataframe_t *dataframe, const char *column,
    bool (*sort_func)(void *value1, void *value2));
dataframe_t *df_groupby(dataframe_t *dataframe, const char *aggregate_by,
    const char **to_aggregate, void *(*agg_func)(void **values, int nb_values));
dataframe_t *df_to_type(dataframe_t *dataframe,
    const char *column, column_type_t downcast);

//utils lib cuddle
bool fill_columns(dataframe_t *df, FILE *fd, const char *sep);
void check_type(dataframe_t *df, char **array);
bool fill_bool(void **column, const char *array);
bool fill_int(void **column, const char *array);
bool fill_uint(void **column, const char *array);
bool fill_float(void **column, const char *array);
bool fill_string(void **column, const char *array);
void print_bool(void *data, dataframe_t *df, FILE *stream, size_t j);
void print_int(void *data, dataframe_t *df, FILE *stream, size_t j);
void print_uint(void *data, dataframe_t *df, FILE *stream, size_t j);
void print_float(void *data, dataframe_t *df, FILE *stream, size_t j);
void print_string(void *data, dataframe_t *df, FILE *stream, size_t j);
int transfer_info(dataframe_t *df, dataframe_t *head, int nb_rows);
int transfer_column_names(dataframe_t *df, dataframe_t *head);
int transfer_column_types(dataframe_t *df, dataframe_t *head);
void free_current_frame(dataframe_t *head);
void print_bool_type(void);
void print_int_type(void);
void print_uint_type(void);
void print_float_type(void);
void print_string_type(void);
void dup_bool(void **dest, void *src);
void dup_int(void **dest, void *src);
void dup_uint(void **dest, void *src);
void dup_float(void **dest, void *src);
void dup_string(void **dest, void *src);
void duplicate_tail_data(dataframe_t *df, dataframe_t *tail,
    size_t pos[2], size_t col);
int transfer_data(dataframe_t *df, dataframe_t *head, int nb_rows);
int check_parameters(dataframe_t *df, const char *column,
    size_t *idx_column);
dataframe_t *df_apply(dataframe_t *dataframe, const char *column,
    void *(*apply_func)(void *value));
void duplicate_data(dataframe_t *df, dataframe_t *head,
    size_t row, size_t col);
int get_column_index(dataframe_t *df, const char *name);
void fill_group_rows(dataframe_t *res, group_t *group,
    void **unique, void *(*agg_func)(void **, int));
void fill_aggregate_columns(dataframe_t *res,
    dataframe_t *df, const char **to_aggregate, int nb_aggr);
int cmp_string(void *first, void *second);
int cmp_int(void *first, void *second);
int cmp_uint(void *first, void *second);
int cmp_float(void *first, void *second);
int cmp_bool(void *first, void *second);
int int_to_string(void **data, bool reverse);
int int_to_bool(void **data, bool reverse);
int int_to_float(void **data, bool reverse);
int float_to_uint(void **data, bool reverse);
int int_to_uint(void **data, bool reverse);
int len_of_float(double nbr, int precision);
int uint_to_string(void **data, bool reverse);
int float_to_string(void **data, bool reverse);
bool is_int(char *str);
int bool_to_string(void **data, bool reverse);
void duplicate_filtered_data(dataframe_t *df, dataframe_t *head,
    size_t rows[2], size_t col);

//free
void free_head(dataframe_t *df);

//utils
char **my_str_to_word_array(char const *str, char const *delim);
int my_str_isnum(char const *str);
char *my_strndup(char const *src, size_t size);
void free_array(char **array);
void cut_new_line(char *line, ssize_t read);
size_t len_of_nb(int nb);
int my_getnbr(char const *str);
float my_getflt(char const *str);
bool is_int(char *str);

int moyenne(dataframe_t *df, const char *column);

#endif
