NAME    = armandomaricon
CC      = cc
CFLAGS  = -Wall -Wextra -Werror
RM      = rm -f

SRCS    = maze.c \
          utils.c \
          ft_42.c \
          generator.c \
          imperfect.c \
          maze_core.c \
          display.c

OBJS    = $(SRCS:.c=.o)

.SILENT: 

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re .SILENT
