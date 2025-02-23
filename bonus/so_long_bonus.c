/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 12:41:38 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/22 03:28:18 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	move_enemy(t_game *game)
{
	int	next_x;

	if (game->enemy_x == -1 || game->enemy_y == -1)
		return ;
	if (game->enemy_speed_counter++ < 5)
		return ;
	game->enemy_speed_counter = 0;
	next_x = game->enemy_x + game->enemy_dir;
	if (game->map[game->enemy_y][next_x] == 'P')
		close_window(game, "YOU LOST!\n");
	if (game->map[game->enemy_y][next_x] != '1' &&
		game->map[game->enemy_y][next_x] != 'E' &&
		game->map[game->enemy_y][next_x] != 'C')
	{
		game->map[game->enemy_y][game->enemy_x] = '0';
		game->enemy_x = next_x;
		game->map[game->enemy_y][game->enemy_x] = 'X';
	}
	else
		game->enemy_dir = -game->enemy_dir;
}

void	find_enemy(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			if (game->map[y][x] == 'X')
			{
				game->enemy_x = x;
				game->enemy_y = y;
				return ;
			}
			x++;
		}
		y++;
	}
	game->enemy_x = -1;
	game->enemy_y = -1;
}

void	update_collectible_animation(t_game *game)
{
	static int	coin_counter = 0;

	coin_counter++;
	if (coin_counter >= 5)
	{
		game->coin_frame++;
		if (game->coin_frame >= 9)
			game->coin_frame = 0;
		coin_counter = 0;
	}
}

int	game_loop(t_game *game)
{
	update_collectible_animation(game);
	move_enemy(game);
	render_map_bonus(game);
	return (0);
}

int	main(int c, char **v)
{
	t_game	game;

	if (c != 2)
		error("invalide number of argument", NULL);
	check_ber(v[1]);
	game.map = read_map(v[1], game.map);
	init_game(&game);
	check_map_bonus(&game);
	game.mlx = mlx_init();
	game.win = mlx_new_window(game.mlx, game.width * 32,
			game.height * 32, "so_long");
	load_textures_bonus(&game);
	render_map_bonus(&game);
	find_player(&game);
	find_enemy(&game);
	mlx_key_hook(game.win, handle_input_bonus, &game);
	mlx_hook(game.win, 17, 0, close_window, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_loop(game.mlx);
	free_map(game.new_map);
	return (0);
}
