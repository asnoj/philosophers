NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g3
LDFLAGS		= -lpthread

SRCS		= main.c \
			  parsing.c \
			  init.c \
			  dinner.c \
			  philo.c \
			  arbitrator.c \
			  write.c \
			  utils.c \
			  safe.c \
			  getters_setters.c \
			  synchro_utils.c \
			  clear.c

OBJS		= $(SRCS:.c=.o)

all:		$(NAME)

$(NAME):	$(OBJS)
			$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

%.o:		%.c philo.h
			$(CC) $(CFLAGS) -c $< -o $@

clean:
			rm -f $(OBJS)

fclean:		clean
			rm -f $(NAME)

re:			fclean all

.PHONY:		all clean fclean re