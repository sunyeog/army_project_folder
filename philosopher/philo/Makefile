CC = cc
CFLAGS = -Wall -Wextra -Werror
SRC = main.c init.c monitor.c philo.c routine.c fork.c parsing.c time.c util.c
OBJ = $(SRC:.c=.o)
NAME = philo
HEAD = philo.h

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c $(HEAD)
	$(CC) $(CFLAGS) -I. -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
