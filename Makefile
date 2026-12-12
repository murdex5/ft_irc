NAME     = ircserv

CC       = g++

CFLAGS   = -Wall -Wextra -Werror -std=c++98

HEADER_DIR	= headers
SRCS_DIR	= Srcs

SRCS		= $(SRCS_DIR)/Server.cpp \
			  main.cpp

OBJS		= $(SRCS:.cpp=.o)
HEADERS		= $(HEADER_DIR)/Server.hpp

all: $(NAME)

%.o: %.cpp $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re