/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_input_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 10:50:31 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/22 02:47:52 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

int	handle_mlx_output_bonus(t_game *game)
{
	int	i;

	i = 0;
	if (!game->exit || !game->wall || !game->floor
		|| !game->player || !game->enemy_frames)
		return (0);
	while (i < 8)
	{
		if (!game->coin_frames[i])
			return (0);
		i++;
	}
	return (1);
}

void	move_player_bonus(t_game *game, int dx, int dy)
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
		close_window(game, "YOU WIN!\n");
	if (game->map[new_y][new_x] == 'X')
		close_window(game, "your lost !");
	if (game->map[new_y][new_x] != 'E')
	{
		game->map[game->player_y][game->player_x] = '0';
		game->player_x = new_x;
		game->player_y = new_y;
		game->map[new_y][new_x] = 'P';
		render_map_bonus(game);
		game->moves++;
	}
}

int	handle_input_bonus(int keycode, t_game *game)
{
	if (keycode == 53)
		close_window(game, NULL);
	else if (keycode == 13 || keycode == 126)
		move_player_bonus(game, 0, -1);
	else if (keycode == 1 || keycode == 125)
		move_player_bonus(game, 0, 1);
	else if (keycode == 0 || keycode == 123)
		move_player_bonus(game, -1, 0);
	else if (keycode == 2 || keycode == 124)
		move_player_bonus(game, 1, 0);
	return (0);
}
