/*
** EPITECH PROJECT, 2025
** my_str_to_word_array
** File description:
** my_str_to_word_array
*/

#include "dataframe.h"

static bool is_delim(char const *delim, char const c)
{
    for (size_t i = 0; delim[i] != '\0'; ++i) {
        if (delim[i] == c)
            return true;
    }
    return false;
}

static void how_many_word(char const *str, char const *delim, size_t *words)
{
    bool in_word = false;
    bool separator = false;

    if (!str || !delim) {
        *words = 0;
        return;
    }
    for (size_t i = 0; str[i] != '\0'; ++i) {
        separator = is_delim(delim, str[i]);
        if (separator && !in_word) {
            continue;
        }
        if (!in_word) {
            ++(*words);
            in_word = true;
        }
        if (separator && in_word)
            in_word = false;
    }
    return;
}

static bool fill_array(char **line, char const *str, size_t *tab)
{
    *line = my_strndup(str + INIT, LEN);
    if (!(*line))
        return false;
    INIT = 0;
    LEN = 0;
    ++IDX;
    return true;
}

static bool word_to_array(char **array, char const *str, char const *delim)
{
    bool separator = false;
    size_t tab[3] = {0, 0, 0};

    for (size_t i = 0; str[i] != '\0'; ++i) {
        separator = is_delim(delim, str[i]);
        if (!separator && LEN == 0)
            INIT = i;
        if (!separator)
            ++LEN;
        if (separator && LEN > 0 && !fill_array(&array[IDX], str, tab))
            return false;
    }
    if (LEN > 0 && !fill_array(&array[IDX], str, tab))
        return false;
    return true;
}

char **my_str_to_word_array(char const *str, char const *delim)
{
    char **array = NULL;
    size_t words = 0;

    if (!str || !delim)
        return NULL;
    how_many_word(str, delim, &words);
    if (words == 0)
        return NULL;
    array = malloc(sizeof(char *) * (words + 1));
    if (!array || !word_to_array(array, str, delim)) {
        free(array);
        return NULL;
    }
    array[words] = NULL;
    return array;
}
