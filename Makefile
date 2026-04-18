
.PHONY: all clean fclean re debug

SRC_PARSING = $(addprefix src/parsing/,		check_input.c		\
											parse_file.c		\
											parse_map.c			\
											helper.c			\
															)

SRC = $(addprefix src/, main.c)	$(SRC_PARSING)	\
								#$(SRC_SIGNALS)

OBJ := $(SRC:src/%.c=build/%.o)

NAME = cub3D

CFLAGS = -Wall -Wextra -Werror  -Ilib/Libft_all -Iinclude

DFLAG = -g

LIB = lib/Libft_all/libft.a

CC = cc

all: $(NAME)


$(NAME): $(OBJ) $(LIB)
		$(CC) $(OBJ) $(LIB) -o $(NAME)

build/%.o: src/%.c include/cub3D.h
		@mkdir -p $(dir $@)
		$(CC) $(CFLAGS) -o $@ -c $<

debug: CFLAGS += $(DFLAG)
debug:	fclean $(NAME)
		@echo "Debug_Build done"

$(LIB):
		$(MAKE) -C lib/Libft_all CFLAGS="$(CFLAGS)"

clean:
		rm -rf build
		$(MAKE) -C lib/Libft_all clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C lib/Libft_all fclean

re: fclean
	$(MAKE) -C lib/Libft_all re
	$(MAKE) all
