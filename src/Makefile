NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
SRCS =	arguments_check_and_parsing.c \
		coder_routine.c \
		init_coder_dongle.c \
		init_data.c \
		main.c \
		mutex_func.c \
		utils_and_free.c

OBJS = $(SRCS:.c=.o)
RM = rm -f
EXEC = $(CC) $(CFLAGS) -o $(NAME) $(OBJS)
all: $(NAME)

$(NAME): $(OBJS)
	$(EXEC)

clean: 
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean $(NAME)

.PHONY: all re clean fclean