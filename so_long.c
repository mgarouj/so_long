/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 15:47:42 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/21 22:37:34 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int c, char **v)
{
	t_game	game;

	if (c != 2)
		error("invalide number of argument", NULL);
	check_ber(v[1]);
	game.map = read_map(v[1], game.map);
	init_game(&game);
	check_map(&game);
	game.mlx = mlx_init();
	game.win = mlx_new_window(game.mlx, game.width * 32,
			game.height * 32, "so_long");
	load_textures(&game);
	render_map(&game);
	find_player(&game);
	mlx_hook(game.win, 2, 1L << 1, handle_input, &game);
	mlx_hook(game.win, 17, 0, close_window, &game);
	mlx_loop(game.mlx);
	free_map(game.new_map);
	return (0);
}
