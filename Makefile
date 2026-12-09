.PHONY: all clean fclean re debug

SRC_PARSING = src/parsing/check_input.c src/parsing/parse_file.c src/parsing/parse_map.c src/parsing/helper.c

SRC_RENDERING = src/rendering/events.c \
                src/rendering/win_init.c \
                src/rendering/render.c \
                src/rendering/raycasting.c \
                src/rendering/raycasting_init.c \
                src/rendering/raycasting_dda.c \
                src/rendering/raycasting_utils.c \
                src/rendering/render_walls.c \
                src/rendering/render_texture.c \
                src/rendering/movement.c \
                src/rendering/movement_update.c

SRC = src/main.c $(SRC_PARSING) $(SRC_RENDERING)

OBJ = $(SRC:src/%.c=build/%.o)

NAME = cub3D

MLX_DIR = lib/minilibx-linux

MLX = $(MLX_DIR)/libmlx_Linux.a

MINILIBFLAGS = -Llib/minilibx-linux -lmlx -lXext -lX11 -lm

CFLAGS = -Wall -Wextra -Werror -Ilib/Libft_all -Iinclude -Ilib/minilibx-linux

DFLAG = -g

LIB = lib/Libft_all/libft.a

CC = cc

all: $(NAME)

$(NAME): $(OBJ) $(LIB) $(MLX)
	$(CC) $(OBJ) $(LIB) $(MINILIBFLAGS) -o $(NAME)

build/%.o: src/%.c include/cub3D.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ -c $<

debug: CFLAGS += $(DFLAG)
debug: fclean $(NAME)
	@echo "Debug_Build done"

$(LIB):
	$(MAKE) -C lib/Libft_all CFLAGS="$(CFLAGS)"
	
$(MLX):
	$(MAKE) -C $(MLX_DIR)

clean:
	rm -rf build
	$(MAKE) -C lib/Libft_all clean
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C lib/Libft_all fclean
	$(MAKE) -C $(MLX_DIR) fclean

re: fclean
	$(MAKE) -C lib/Libft_all re
	$(MAKE) all
