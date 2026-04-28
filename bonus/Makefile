CC       = epiclang
NAME     = panoramix
TEST_NAME = unit_tests

SRC      = 	src/main.c		\
			src/battle.c	\

OBJ      = $(SRC:.c=.o)

TEST_GCNO = *.gcno
TEST_GCDA = *.gcda

CFLAGS   = -pthread -I./include -Wextra -Wall -Wshadow

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ)

tests_run:
	$(CC) -o $(TEST_NAME) $(SRC_TESTS) --coverage -lcriterion
	./$(TEST_NAME)
	gcovr --exclude tests

clean:
	rm -rf $(OBJ)
	rm -rf $(TEST_OBJ)
	rm -rf $(TEST_GCNO)
	rm -rf $(TEST_GCDA)

fclean: clean
	rm -rf $(NAME)
	rm -rf $(TEST_NAME)

re: fclean all

.PHONY: all clean fclean re tests_run