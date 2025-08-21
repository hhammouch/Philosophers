NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g

SRC = main.c parsing.c utils.c init.c monitor.c


all: $(NAME)

$(NAME): $(SRC)
		cc $(FLAGS) $(SRC) -o $(NAME)

clean:
		@rm -f $(NAME)

fclean: clean
		@rm -f $(NAME)

re: fclean all

.PHONY: all clean
