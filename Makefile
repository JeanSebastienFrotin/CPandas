##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

CC 			:= epiclang

SRC/				= 	src/
READ/				= 	src/df_read_csv/
WRITE/				= 	src/write_csv/
INFO/ 				= 	src/df_info/
HEAD_TAIL/ 			= 	src/head_tail/
FREE/				=	src/free/
UTILITIES/			=	src/utilities/
UTILS/				=	src/utils/
TRANSFORMATION/		=	src/transformation/
AGGREGATION/ 		=	src/aggregation/
TEST/				=	tests/

CFLAGS  	= -Wall -Wextra

CPPFLAGS 	= -iquote ./include/

SRC	=	$(READ/)df_read_csv.c				\
		$(READ/)fill_columns.c 				\
		$(READ/)types.c 					\
		$(READ/)fill_by_type.c 				\
		$(WRITE/)df_write_csv.c 			\
		$(WRITE/)write_data.c 				\
		$(HEAD_TAIL/)df_head.c 				\
		$(HEAD_TAIL/)df_tail.c 				\
		$(HEAD_TAIL/)duplicate.c 			\
		$(HEAD_TAIL/)call_duplicate.c 		\
		$(HEAD_TAIL/)transfer_info.c 		\
		$(INFO/)df_info.c 					\
		$(INFO/)print_types.c 				\
		$(SRC/)shape.c 						\
		$(SRC/)df_describe.c 				\
		$(SRC/)df_filter.c 					\
		$(SRC/)df_sort.c 					\
		$(UTILITIES/)df_free.c 				\
		$(UTILITIES/)get_value.c 			\
		$(UTILITIES/)get_values.c 			\
		$(UTILITIES/)get_unique_values.c 	\
		$(UTILITIES/)cmp_values.c			\
		$(TRANSFORMATION/)df_apply.c 		\
		$(TRANSFORMATION/)df_to_type.c 		\
		$(TRANSFORMATION/)int_cast.c 		\
		$(TRANSFORMATION/)string_cast.c 	\
		$(AGGREGATION/)df_groupby.c 		\
		$(AGGREGATION/)fill_groupby.c 		\
		$(FREE/)free_head.c					\
		$(UTILS/)stwa.c						\
		$(UTILS/)is_int.c					\
		$(UTILS/)my_getnbr.c				\
		$(UTILS/)my_getflt.c				\
		$(UTILS/)len_of_nb.c				\
		$(UTILS/)cut_new_line.c				\
		$(UTILS/)str_is_num.c				\
		$(UTILS/)my_strndup.c				\
		$(UTILS/)free_array.c				\
		$(SRC/)moyenne.c

TESTSRC 	=	$(TEST/)utils_test.c 			\
				$(TEST/)aggregation_test.c 		\
				$(TEST/)basic_ope.c				\
				$(TEST/)check_param_test.c		\
				$(TEST/)check_type.c 			\
				$(TEST/)fill_test.c 			\
				$(TEST/)filter_test.c 			\
				$(TEST/)read_write.c			\
				$(TEST/)sort_test.c 			\
				$(TEST/)transformation_test.c 	\
				$(TEST/)utilities_test.c


OBJ	=	$(SRC:.c=.o)

NAME	=	libcuddle.a

TEST_FLAG	=	--coverage -lcriterion

TEST_NAME	=	test

all:	$(NAME)

$(NAME):	$(OBJ)
	ar rc -o $(NAME) $(OBJ)

test: $(NAME)
	gcc main.c -Iinclude -L. -lcuddle -o cuddle -lm

debug: fclean
	gcc -g3 -fsanitize=address,leak main.c $(SRC) -iquote ./include/ -lm -o cuddle

tests_run: fclean
	$(CC) -o $(TEST_NAME) $(SRC) $(TESTSRC) $(CPPFLAGS) $(TEST_FLAG) -lm -lcriterion
	./$(TEST_NAME)
	gcovr --exclude tests/ --gcov-executable "llvm-cov-20 gcov"
	gcovr --exclude tests/ --txt-metric branch --gcov-executable "llvm-cov-20 gcov"

coverage: fclean tests_run
	gcovr --exclude tests/ \
	--gcov-executable "llvm-cov-20 gcov" \
	--html-details coverage.html
	xdg-open coverage.html

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)
	$(RM) cuddle
	$(RM) test
	$(RM) *.gcda
	$(RM) *.gcno
	$(RM) *.css
	$(RM) *.html

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re tests_run coverage debug test
