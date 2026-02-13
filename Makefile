SRC = $(wildcard src/*.c src/*/*.c)
OBJ = $(SRC:.c=.o)
OBJ := $(OBJ:src/%=%)
OBJ := $(addprefix obj/, $(OBJ))

CC = gcc
LD = gcc

LIBS_INCLUDE = 
LIBS = 
CFLAGS = -Wall -Wextra -Iinclude $(LIBS_INCLUDE) -g -rdynamic -std=c99
LDFLAGS = -rdynamic

NAME = computerv1

all: $(NAME)

$(NAME): $(OBJ) $(LIBS)
	$(LD) $(LDFLAGS) $^ $(LIBS) -o $@

obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)
	rm -rf $(LIBS)

re: fclean all

.PHONY: re fclean clean all
