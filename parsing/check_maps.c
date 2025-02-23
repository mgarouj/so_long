/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_maps.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 18:59:14 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/20 16:56:38 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	check_map_is_rectangle(char **map)
{
	int	len;
	int	i;

	if (!map || !map[0])
		error("map is not rectangle ", map);
	len = ft_strlen(map[0]);
	i = 1;
	while (map[i])
	{
		if (len != ft_strlen(map[i]))
			error("map is not rectangle ", map);
		i++;
	}
}

void	check_walls(char **map)
{
	int	i;
	int	hight;
	int	wight;

	if (!map || !map[0])
		return ;
	i = 0;
	wight = ft_strlen(map[0]);
	hight = ft_str_hight(map);
	while (i < wight)
	{
		if (map[hight - 1][i] != '1' || map[0][i] != '1')
			error("invalide walls ", map);
		i++;
	}
	i = 0;
	while (i < hight)
	{
		if (map[i][wight - 1] != '1' || map[i][0] != '1')
			error("invalide walls ", map);
		i++;
	}
}

void	check_element(char **map, t_data *x, t_game *game)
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
		error("invalid element", map);
}

void	check_map(t_game *game)
{
	t_data	x;

	(1) && (x.p = 0, x.e = 0, x.c = 0, x.i = 0, x.j = 0);
	check_map_is_rectangle(game->map);
	check_walls(game->map);
	check_element(game->map, &x, game);
	game->new_map = cpy_map(game->map);
	flood_fill(game->new_map, game);
	check_size_window(game);
}
