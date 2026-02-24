NAME = libstu.a
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

TEST_SRCS = $(wildcard test/*.c)
TEST_OBJS = $(TEST_SRCS:.c=.o)

CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJS)
        ar rc $(NAME) $(OBJS)

ut.out: $(OBJS) $(TEST_OBJS)
        $(CC) $(CFLAGS) $(OBJS) $(TEST_OBJS) -lcriterion -o ut.out

clean:
        rm -f $(OBJS)
        rm -f $(TEST_OBJS)

fclean: clean
        rm -f $(NAME)
        rm -f ut.out

re: fclean all

.PHONY: all clean fclean re
