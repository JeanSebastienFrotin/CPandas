/*
** EPITECH PROJECT, 2026
** Cuddle
** File description:
** utils_test.c
*/

#include "dataframe.h"
#include <criterion/criterion.h>

Test(my_strndup, basic_strndup)
{
    char *str = my_strndup((const char *)"hello world", 5);

    cr_assert_str_eq(str, "hello");
}

Test(my_strndup, NULL_str)
{
    char *str = my_strndup(NULL, 5);

    cr_assert_null(str);
}

Test(my_strndup, size_too_big)
{
    char *str = my_strndup("hello", 10);

    cr_assert_str_eq(str, "hello");
}

Test(cut_new_line, remove_newline)
{
    char str[] = "hello\n";

    cut_new_line(str, 6);
    cr_assert_str_eq(str, "hello");
}

Test(cut_new_line, no_newline)
{
    char str[] = "hello";

    cut_new_line(str, 5);
    cr_assert_str_eq(str, "hello");
}

Test(my_str_isnum, integer)
{
    cr_assert_eq(my_str_isnum("12345"), 1);
}

Test(my_str_isnum, negative_integer)
{
    cr_assert_eq(my_str_isnum("-42"), 1);
}

Test(my_str_isnum, float_number)
{
    cr_assert_eq(my_str_isnum("12.34"), 1);
}

Test(my_str_isnum, multiple_dots)
{
    cr_assert_eq(my_str_isnum("12.3.4"), 0);
}

Test(my_str_isnum, letters)
{
    cr_assert_eq(my_str_isnum("12a3"), 0);
}

Test(my_str_isnum, empty_string)
{
    cr_assert_eq(my_str_isnum(""), 0);
}

Test(my_str_isnum, null_string)
{
    cr_assert_eq(my_str_isnum(NULL), 0);
}

Test(my_str_isnum, ending_with_dot)
{
    cr_assert_eq(my_str_isnum("123."), 0);
}

Test(my_str_isnum, starting_with_dot)
{
    cr_assert_eq(my_str_isnum(".123"), 0);
}

Test(my_str_to_word_array, basic_split)
{
    char **array = my_str_to_word_array("hello world test", " ");

    cr_assert_str_eq(array[0], "hello");
    cr_assert_str_eq(array[1], "world");
    cr_assert_str_eq(array[2], "test");
    cr_assert_null(array[3]);
}

Test(my_str_to_word_array, multiple_delim)
{
    char **array = my_str_to_word_array("a,b,c", ",");

    cr_assert_str_eq(array[0], "a");
    cr_assert_str_eq(array[1], "b");
    cr_assert_str_eq(array[2], "c");
}

Test(my_str_to_word_array, delim_at_start)
{
    char **array = my_str_to_word_array(",hello,world", ",");

    cr_assert_str_eq(array[0], "hello");
    cr_assert_str_eq(array[1], "world");
}

Test(my_str_to_word_array, null_str)
{
    char **array = my_str_to_word_array(NULL, ",");

    cr_assert_null(array);
}

Test(my_str_to_word_array, null_delim)
{
    char **array = my_str_to_word_array("hello", NULL);

    cr_assert_null(array);
}

Test(my_str_to_word_array, only_delim)
{
    char **array = my_str_to_word_array(",,,", ",");

    cr_assert_null(array);
}
