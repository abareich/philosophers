CC=cc
CFLAGS=-Wall -Wextra -Werror
SRC=main.c init.c cleanup.c monitor.c routine.c thread.c utils.c utils_1.c utils_2.c
OBJ=$(SRC:.c=.o)
NAME=philo

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

%.o: %.c philosophers.h
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
