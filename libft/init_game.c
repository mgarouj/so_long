/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/07 20:44:35 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/20 17:10:47 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	ft_num_len(int n)
{
	int	len;

	if (n <= 0)
		len = 1;
	else
		len = 0;
	while (n)
	{
		n /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	char	*str;
	long	nbr;
	int		len;

	nbr = n;
	len = ft_num_len(nbr);
	str = (char *)malloc(len + 1);
	if (!str)
		return (NULL);
	str[len--] = '\0';
	if (nbr < 0)
	{
		str[0] = '-';
		nbr = -nbr;
	}
	if (nbr == 0)
		str[0] = '0';
	while (nbr > 0)
	{
		str[len--] = (nbr % 10) + '0';
		nbr /= 10;
	}
	return (str);
}

void	init_game(t_game *game)
{
	game->moves_str = "0";
	game->enemy_dir = 1;
	game->enemy_speed_counter = 0;
	game->height = ft_str_hight(game->map);
	game->width = ft_strlen(game->map[0]);
	game->player_x = -1;
	game->player_y = -1;
	game->collectibles = 0;
	game->moves = 0;
	game->wall = NULL;
	game->floor = NULL;
	game->player = NULL;
	game->exit = NULL;
	game->collectible = NULL;
}

void	find_player(t_game *game)
{
	int	y;
	int	x;

	if (!game->map)
		return ;
	y = 0;
	while (y < game->height)
	{
		x = 0;
		while (x < game->width)
		{
			if (game->map[y][x] == 'P')
			{
				game->player_x = x;
				game->player_y = y;
				return ;
			}
			x++;
		}
		y++;
	}
}
