NAME = ircserv

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
INCLUDE = -Iinclude

SRC_DIR = src
OBJ_DIR = .obj

SRCS = $(SRC_DIR)/Server.cpp \
		$(SRC_DIR)/Utils.cpp \
		$(SRC_DIR)/Client.cpp \
		$(SRC_DIR)/Commands.cpp \
		$(SRC_DIR)/main.cpp

OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

RED     = \033[1;31m
GREEN   = \033[1;32m
BLUE    = \033[1;34m
RESET   = \033[0m

all: $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@printf "\033[0;37m Generating $(NAME) objects... %-33.33s\r" "$@"
	@$(CXX) $(CXXFLAGS) $(INCLUDE) -c $< -o $@
	@printf "\033[0K"

$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $@
	@printf "\033[0K\r$(GREEN)✔ Build complete: $(NAME)$(RESET)\n"


clean:
	@rm -rf $(OBJ_DIR)
	@printf "$(RED)Removed object files.$(RESET)\n"

fclean: clean
	@rm -f $(NAME)
	@printf "$(RED)Removed executable: $(NAME).$(RESET)\n"

re:
	@printf "$(BLUE)Rebuilding...$(RESET)\n"
	@$(MAKE) -s fclean
	@$(MAKE) -s all

.PHONY: all clean fclean re
