CC       = gcc
NAME     = panoramix
TEST_NAME = unit_tests

SRC      = 	src/main.c		\
			src/battle.c	\
			src/utils.c		\

OBJ      = $(SRC:.c=.o)

SRC_TESTS = src/battle.c src/utils.c tests/test_utils.c tests/test_battle.c tests/test_main.c
OBJ_TESTS = $(SRC_TESTS:.c=.o)

TEST_GCNO = *.gcno
TEST_GCDA = *.gcda
GCNO_ALL = src/*.gcno tests/*.gcno
GCDA_ALL = src/*.gcda tests/*.gcda

CFLAGS   = -pthread -I./include -Wextra -Wall -Wshadow
TEST_CFLAGS = $(CFLAGS) --coverage

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS)

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS)

test_run_unit: $(NAME)
	$(CC) -o $(TEST_NAME) $(SRC_TESTS) $(TEST_CFLAGS) -lcriterion
	./$(TEST_NAME)
	gcovr --exclude tests --print-summary

test_run_functional: $(NAME)
	python3 tests/run_functional_tests.py

test_run: $(NAME)
	$(CC) -o $(TEST_NAME) $(SRC_TESTS) $(TEST_CFLAGS) -lcriterion
	./$(TEST_NAME)
	gcovr --exclude tests --print-summary
	python3 tests/run_functional_tests.py

tests_run: fclean
	$(CC) -o $(TEST_NAME) $(SRC_TESTS) $(TEST_CFLAGS) -lcriterion
	./$(TEST_NAME)
	gcovr --exclude tests --print-summary

clean:
	rm -rf $(OBJ)
	rm -rf $(OBJ_TESTS)
	rm -rf $(GCNO_ALL)
	rm -rf $(GCDA_ALL)

fclean: clean
	rm -rf $(NAME)
	rm -rf $(TEST_NAME)

re: fclean all

.PHONY: all clean fclean re tests_run test_run_unit test_run_functional test_run_all