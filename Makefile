NAME = push_swap
BONUS = checker
BONUS_PATH = bonus
CC = cc
CFLAGS = -Werror -Wextra -Wall

SRC =	main.c \
		input_validation.c \
		general_utils.c \
		lst_operations.c \
		lst_utils.c \
		operations.c \
		sort.c \
		sort_utils.c \
		algorithms.c \
		sort_four_utils.c

BONUS_SRC = $(BONUS_PATH)/checker.c \
			$(BONUS_PATH)/get_next_line.c \
			$(BONUS_PATH)/get_next_line_utils.c \
			$(BONUS_PATH)/checker_operations.c \
			input_validation.c \
			general_utils.c \
			lst_operations.c \
			lst_utils.c

OBJ = $(SRC:.c=.o)
BONUS_OBJ = $(BONUS_SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) -o $(BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BONUS_OBJ)

fclean: clean
	rm -f $(NAME) $(BONUS)
	
re: fclean all

.PHONY: all clean fclean re bonus
