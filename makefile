NAME        = libstu.a
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -Iinclude

SRCS        = $(wildcard src/*.c)
OBJS        = $(SRCS:.c=.o)

TEST_SRCS   = $(wildcard test/*.c)
TEST_OBJS   = $(TEST_SRCS:.c=.o)

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# $(NAME): $(OBJS)
# 	ar rcs $(NAME) $(OBJS)

ut.out: $(OBJS) $(TEST_OBJS) libstu.a
	$(CC) $(CFLAGS) $(OBJS) $(TEST_OBJS) libstu.a -lcriterion -o ut.out

clean:
	rm -f $(OBJS) $(TEST_OBJS)

fclean: clean
	rm -f $(NAME) ut.out

re: fclean all

libstu.a:
	$(MAKE) -C ../libstu libstu.a
	cp ../libstu/libstu.a .

.PHONY: all clean fclean re
