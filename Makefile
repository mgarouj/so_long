CC = cc
MLX_FLAGS = -lmlx -framework OpenGL -framework AppKit
C_FLAGS = -Wall -Wextra -Werror
NAME = so_long
SRC = get_next_line/get_next_line.c get_next_line/get_next_line_utils.c\
	handle_error/error.c\
	libft/ft_lib.c libft/ft_split.c libft/init_game.c\
	mlx/handle_input.c mlx/render_map.c\
	parsing/check_maps.c parsing/cpy_map.c parsing/flood_fill.c parsing/check_size.c\
	so_long.c
OBJ = $(SRC:.c=.o)

NAME_B = so_long_bonus
SRC_BONUS = libft/ft_lib.c libft/ft_split.c libft/init_game.c\
	handle_error/error.c\
	get_next_line/get_next_line.c get_next_line/get_next_line_utils.c\
	parsing/check_maps.c parsing/cpy_map.c parsing/flood_fill.c\
	mlx/handle_input.c mlx/render_map.c\
	bonus/check_map_bonus.c bonus/load_textures_bonus.c bonus/handle_input_bonus.c\
	bonus/so_long_bonus.c parsing/check_size.c
OBJ_BONUS = $(SRC_BONUS:.c=.o)


all: $(NAME)

bonus:$(NAME_B)

$(NAME_B):$(OBJ_BONUS)
	$(CC) $(C_FLAGS) $(OBJ_BONUS) $(MLX_FLAGS) -o $(NAME_B)

$(NAME): $(OBJ)
	$(CC) $(C_FLAGS) $(OBJ) $(MLX_FLAGS) -o $(NAME)

%.o: %.c so_long.h get_next_line/get_next_line.h
	$(CC) $(C_FLAGS) -c $< -o $@

bonus/%.o: so_long bonus/%.c bonus/so_long_bonus.h get_next_line/get_next_line.h
	$(CC) $(C_FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(OBJ_BONUS)

fclean: clean
	rm -f $(NAME) $(NAME_B)

re: fclean all