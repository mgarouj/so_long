/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_input.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 10:32:24 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/21 22:38:24 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	close_window(t_game *game, char *str)
{
	if (str)
		ft_putstr_fd(str, 1);
	if (game->map)
		free_map(game->map);
	if (game->new_map)
		free_map(game->new_map);
	mlx_destroy_window(game->mlx, game->win);
	exit(0);
	return (0);
}

void	put_moves(t_game *game)
{
	ft_putnbr_fd(++game->moves, 1);
	write(1, "\n", 1);
}

void	move_player(t_game *game, int dx, int dy)
{
	int	new_x;
	int	new_y;

	new_x = game->player_x + dx;
	new_y = game->player_y + dy;
	if (game->map[new_y][new_x] == '1')
		return ;
	if (game->map[new_y][new_x] == 'C')
		game->collectibles--;
	if (game->map[new_y][new_x] == 'E' && !game->collectibles)
		close_window(game, "YOU WIN !\n");
	if (game->map[new_y][new_x] != 'E')
	{
		game->map[game->player_y][game->player_x] = '0';
		put_moves(game);
		game->player_x = new_x;
		game->player_y = new_y;
		game->map[new_y][new_x] = 'P';
		render_map(game);
	}
}

int	handle_input(int keycode, t_game *game)
{
	if (keycode == 53)
		close_window(game, NULL);
	else if (keycode == 13 || keycode == 126)
		move_player(game, 0, -1);
	else if (keycode == 1 || keycode == 125)
		move_player(game, 0, 1);
	else if (keycode == 0 || keycode == 123)
		move_player(game, -1, 0);
	else if (keycode == 2 || keycode == 124)
		move_player(game, 1, 0);
	return (0);
}
