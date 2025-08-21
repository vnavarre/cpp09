NAME = BitcoinExchange
SRC =   main.cpp \
        BitcoinExchange.cpp \

OBJ = $(SRC:.cpp=.o)

CC = c++
CXXFLAGS = -Wall -Werror -Wextra -std=c++98 -g

all: $(NAME)
$(NAME): $(OBJ)
		$(CC) $(OBJ) -o $(NAME)

clean:
	@rm -rf $(OBJ)

fclean: clean
	@rm -rf $(NAME)

re: clean all

.PHONY: all, clean, fclean, re%  