/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_size.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 21:53:07 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/21 22:27:22 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	check_size_window(t_game *game)
{
	if (game->width > 80 || game->height > 44)
	{
		free_map(game->new_map);
		error("invalide size! \n", game->map);
	}
}
