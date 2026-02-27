NAME = minishell.a

CC = cc

CFLAGS = -Wall -Wextra -Werror

SRCS = main.c signals.c pipeline.c singlecmd.c \
       pipehelpers.c execexternal.c path.c helpers.c \
       cd.c echo.c env.c exit.c export.c unset.c pwd.c \
       ft_split.c utils.c \

OBJS = $(SRCS:.c=.o)

LIBS = -lreadline

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re