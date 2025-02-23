/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 16:00:19 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/20 14:46:23 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
		free(map[i++]);
	free(map);
}

void	error(char *str, char **map)
{
	if (str)
	{
		ft_putstr_fd("ERROR :", 2);
		ft_putstr_fd(str, 2);
	}
	if (map)
		free_map(map);
	exit(1);
}
