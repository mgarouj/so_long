/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgarouj <mgarouj@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 15:46:42 by mgarouj           #+#    #+#             */
/*   Updated: 2025/02/20 17:12:13 by mgarouj          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "get_next_line/get_next_line.h"
# include "mlx.h"
# include <fcntl.h>
# include <limits.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_data
{
	int	p;
	int	e;
	int	c;
	int	i;
	int	j;
}	t_data;

typedef struct s_game
{
	char	**map;
	char	**new_map;
	char	*moves_str;
	int		enemy_dir;
	int		enemy_speed_counter;
	void	*coin_frames[9];
	int		coin_frame;
	void	*enemy_frames;
	int		enemy_x;
	int		enemy_y;
	void	*mlx;
	void	*win;
	int		width;
	int		height;
	int		player_x;
	int		player_y;
	int		moves;
	void	*player;
	void	*wall;
	void	*floor;
	void	*exit;
	void	*collectible;
	int		collectibles;
}	t_game;

void		ft_putstr_fd(char *s, int fd);
int			ft_strlen(const char *s);
int			ft_str_hight(char **map);
char		**ft_split(char const *s, char c);
char		*ft_strdup(const char *s1);
void		ft_putnbr_fd(int n, int fd);
char		*ft_itoa(int n);

void		error(char *str, char **map);
void		free_map(char **map);

char		**cpy_map(char **map);
void		check_map(t_game *game);
void		flood_fill(char **map, t_game *game);
int			check_in_map(char **map);
char		**read_map(char *file_name, char **map);
void		check_ber(char *ber);
int			file_is_valide(char *file);
void		check_map_is_rectangle(char **map);
void		check_walls(char **map);
void		check_element(char **map, t_data *x, t_game *game);
void		check_size_window(t_game *game);

void		load_textures(t_game *game);
void		init_game(t_game *game);
void		find_player(t_game *game);
void		render_map(t_game *game);
int			handle_input(int keycode, t_game *game);
int			close_window(t_game *game, char *str);
void		move_player(t_game *game, int dx, int dy);
void		put_moves(t_game *game);

#endif