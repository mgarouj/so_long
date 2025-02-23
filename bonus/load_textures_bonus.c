/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 21:34:41 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/22 02:46:57 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	render_moves_bonus(t_game *game)
{
	game->moves_str = ft_itoa(game->moves);
	mlx_string_put(game->mlx, game->win, 20, 20, 0xFFFFFF, game->moves_str);
	free(game->moves_str);
}

void	render_norm(t_game *game, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		game->floor, x * 32, y * 32);
	if (game->map[y][x] == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->wall, x * 32, y * 32);
	if (game->map[y][x] == 'E')
		mlx_put_image_to_window(game->mlx, game->win,
			game->exit, x * 32, y * 32);
	if (game->map[y][x] == 'C')
		mlx_put_image_to_window(game->mlx, game->win,
			game->coin_frames[game->coin_frame], x * 32, y * 32);
	if (game->map[y][x] == 'P')
		mlx_put_image_to_window(game->mlx, game->win,
			game->player, x * 32, y * 32);
	if (game->map[y][x] == 'X')
		mlx_put_image_to_window(game->mlx, game->win,
			game->enemy_frames, x * 32, y * 32);
}

void	render_map_bonus(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			render_moves_bonus(game);
			render_norm(game, x, y);
			x++;
		}
		y++;
	}
}

void	file_coin(t_game *game, int *w, int *h)
{
	game->coin_frames[0] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin1.xpm", w, h);
	game->coin_frames[1] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin2.xpm", w, h);
	game->coin_frames[2] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin3.xpm", w, h);
	game->coin_frames[3] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin4.xpm", w, h);
	game->coin_frames[4] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin5.xpm", w, h);
	game->coin_frames[5] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin6.xpm", w, h);
	game->coin_frames[6] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin7.xpm", w, h);
	game->coin_frames[7] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin8.xpm", w, h);
	game->coin_frames[8] = mlx_xpm_file_to_image(game->mlx,
			"./textures/goldCoin9.xpm", w, h);
	game->coin_frame = 0;
}

void	load_textures_bonus(t_game *game)
{
	int	w;
	int	h;

	if (!file_is_valide("./textures/door.xpm")
		|| !file_is_valide("./textures/wall.xpm")
		|| !file_is_valide("./textures/floor.xpm")
		|| !file_is_valide("./textures/player.xpm")
		|| !file_is_valide("./textures/enemy.xpm"))
		error("cant open the file of texture\n", game->map);
	game->exit = mlx_xpm_file_to_image(game->mlx,
			"./textures/door.xpm", &w, &h);
	game->wall = mlx_xpm_file_to_image(game->mlx,
			"./textures/wall.xpm", &w, &h);
	file_coin(game, &w, &h);
	game->floor = mlx_xpm_file_to_image(game->mlx,
			"./textures/floor.xpm", &w, &h);
	game->player = mlx_xpm_file_to_image(game->mlx,
			"./textures/player.xpm", &w, &h);
	game->enemy_frames = mlx_xpm_file_to_image(game->mlx,
			"./textures/enemy.xpm", &w, &h);
	if (!handle_mlx_output_bonus(game))
		(free_map(game->new_map), error("in img\n", game->map));
}
