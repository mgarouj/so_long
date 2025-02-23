/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cpy_map.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:43:13 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/22 02:13:57 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

char	**read_map(char *file_name, char **map)
{
	char	*line;
	int		fd;
	char	*s;
	char	*tmp;

	s = NULL;
	fd = open(file_name, O_RDONLY);
	if (fd < 0)
		error("cant open file descreptor ", NULL);
	line = get_next_line(fd);
	if (!line)
		(close(fd), error("empty map", NULL));
	while (line)
	{
		tmp = s;
		s = ft_strjoin(s, line);
		(free(line), free(tmp));
		line = get_next_line(fd);
	}
	if (s[ft_strlen(s) - 1] == '\n')
		(close(fd), free(s), error("error in map", NULL));
	map = ft_split(s, '\n');
	if (!map)
		(close(fd), free(s), error("failed allocate memory", NULL));
	return (free(s), close(fd), map);
}

void	check_ber(char *ber)
{
	int	len;

	len = ft_strlen(ber);
	if (len < 4)
		error("invalide file name", NULL);
	if (!(ber[len - 4] == '.' && ber[len - 3] == 'b'
			&& ber[len - 2] == 'e' && ber[len - 1] == 'r'))
		error("invalide file name", NULL);
}

char	**cpy_map(char **map)
{
	int		hieght;
	int		i;
	char	**new_map;

	hieght = ft_str_hight(map);
	new_map = malloc(sizeof(char *) * hieght + 1);
	if (!new_map)
		error("cant allocate memory! \n", NULL);
	i = 0;
	while (map[i])
	{
		new_map[i] = ft_strdup(map[i]);
		if (!new_map[i])
			exit(1);
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}
