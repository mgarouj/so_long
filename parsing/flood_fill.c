/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 14:16:58 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/20 16:57:16 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	flood_fill_util(char **map, int x, int y)
{
	if (map[x][y] == '1' || map[x][y] == 'F')
		return ;
	if (map[x][y] == 'E')
	{
		map[x][y] = 'F';
		return ;
	}
	map[x][y] = 'F';
	flood_fill_util(map, x + 1, y);
	flood_fill_util(map, x - 1, y);
	flood_fill_util(map, x, y + 1);
	flood_fill_util(map, x, y - 1);
}

int	check_in_map(char **map)
{
	int	y;
	int	x;

	if (!map)
		return (0);
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'C' || map[y][x] == 'E')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

void	flood_fill(char **map, t_game *game)
{
	int		x;
	int		y;

	x = 0;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
		{
			if (map[x][y] == 'P')
			{
				flood_fill_util(map, x, y);
				break ;
			}
			y++;
		}
		x++;
	}
	if (!check_in_map(map))
		(free_map(game->map), error("invalide path !\n", map));
}
