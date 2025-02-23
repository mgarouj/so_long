/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 21:18:25 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/22 02:42:35 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "../so_long.h"

typedef struct s_enemy
{
	int				x;
	int				y;
	struct s_enemy	*next;
}	t_enemy;
typedef struct s_node
{
	int	x;
	int	y;
	int	steps;
}	t_node;
void	check_map_bonus(t_game *game);
int		handle_mlx_output_bonus(t_game *game);
void	load_textures_bonus(t_game *game);
void	render_map_bonus(t_game *game);
int		handle_input_bonus(int keycode, t_game *game);
int		game_loop(t_game *game);
#endif