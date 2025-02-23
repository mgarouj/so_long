/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 20:55:38 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/22 03:33:56 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	file_is_valide(char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (0);
	close (fd);
	return (1);
}

int	handle_mlx_output(t_game *game)
{
	if (!game->exit || !game->wall || !game->collectible
		|| !game->floor || !game->player)
		return (0);
	return (1);
}

void	load_textures(t_game *game)
{
	int	w;
	int	h;

	if (!file_is_valide("./textures/door.xpm")
		|| !file_is_valide("./textures/wall.xpm")
		||!file_is_valide("./textures/collect.xpm")
		|| !file_is_valide("./textures/floor.xpm")
		||!file_is_valide("./textures/player.xpm"))
		error("cant open the file of texture\n", game->map);
	game->exit = mlx_xpm_file_to_image(game->mlx,
			"./textures/door.xpm", &w, &h);
	game->wall = mlx_xpm_file_to_image(game->mlx,
			"./textures/wall.xpm", &w, &h);
	game->collectible = mlx_xpm_file_to_image(game->mlx,
			"./textures/collect.xpm", &w, &h);
	game->floor = mlx_xpm_file_to_image(game->mlx,
			"./textures/floor.xpm", &w, &h);
	game->player = mlx_xpm_file_to_image(game->mlx,
			"./textures/player.xpm", &w, &h);
	if (!handle_mlx_output(game))
		(free_map(game->new_map), error("failed in img\n", game->map));
}

void	put_img(t_game *game, int x, int y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		game->floor, x * 32, y * 32);
	if (game->map[y][x] == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->wall, x * 32, y * 32);
	if (game->map[y][x] == 'E')
		mlx_put_image_to_window(game->mlx, game->win,
			game->exit, x * 32, y * 32);
	if (game->map[y][x] == 'P')
		mlx_put_image_to_window(game->mlx, game->win,
			game->player, x * 32, y * 32);
	if (game->map[y][x] == 'C')
		mlx_put_image_to_window(game->mlx, game->win,
			game->collectible, x * 32, y * 32);
}

void	render_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			put_img(game, x, y);
			x++;
		}
		y++;
	}
}
