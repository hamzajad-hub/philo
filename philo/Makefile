NAME = philo
CFLAGS = -Wall -Wextra -Werror -pthread -O3
CC = cc -fsanitize=thread
SRC = philo.c parse.c utils.c init.c actions.c routines.c sync.c 
OBJ_DIR = .obj/
OBJ = $(SRC:%.c=$(OBJ_DIR)%.o)
HEADER = philo.h sync.h

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

$(OBJ_DIR)%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all clean fclean re
