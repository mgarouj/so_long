/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 21:26:22 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/20 17:25:05 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	flood_fill_util_bonus(char **map, int x, int y)
{
	if (x < 0 || y < 0 || !map[x] || !map[x][y] ||
		map[x][y] == '1' || map[x][y] == 'F' || map[x][y] == 'X')
		return ;
	if (map[x][y] == 'E')
	{
		map[x][y] = 'F';
		return ;
	}
	map[x][y] = 'F';
	flood_fill_util_bonus(map, x + 1, y);
	flood_fill_util_bonus(map, x - 1, y);
	flood_fill_util_bonus(map, x, y + 1);
	flood_fill_util_bonus(map, x, y - 1);
}

void	flood_fill_bonus(char **map, t_game *game)
{
	int	x;
	int	y;

	x = 0;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
		{
			if (map[x][y] == 'P')
			{
				flood_fill_util_bonus(map, x, y);
				break ;
			}
			y++;
		}
		x++;
	}
	if (!check_in_map(map))
		(free_map(game->map), error("invalide path !\n", map));
}

void	check_element_bonus(char **map, t_data *x, t_game *game)
{
	if (!map || !map[0])
		return ;
	while (map[x->i])
	{
		while (map[x->i][x->j])
		{
			if (map[x->i][x->j] == 'P')
				x->p++;
			else if (map[x->i][x->j] == 'E')
				x->e++;
			else if (map[x->i][x->j] == 'C')
			{
				x->c++;
				game->collectibles = x->c;
			}
			x->j++;
		}
		x->i++;
		x->j = 0;
	}
	if (x->p != 1 || x->e != 1 || x->c < 1)
		error("Invalid element in map!", map);
}

void	check_map_bonus(t_game *game)
{
	t_data	x;

	(1) && (x.p = 0, x.e = 0, x.c = 0, x.i = 0, x.j = 0);
	check_map_is_rectangle(game->map);
	check_walls(game->map);
	check_element_bonus(game->map, &x, game);
	game->new_map = cpy_map(game->map);
	flood_fill_bonus(game->new_map, game);
	check_size_window(game);
}
