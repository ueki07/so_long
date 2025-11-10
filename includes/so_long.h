/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 14:16:20 by aguilleu          #+#    #+#             */
/*   Updated: 2025/11/10 18:23:33 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1000000

# endif

# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <unistd.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include "../minilibx-linux/mlx.h"
# include "../minilibx-linux/mlx_int.h"

typedef struct s_data
{
	void	*mlx;
	void	*win;
	void	*img;
	int		count;
	char	*n;
	char	*w;
	char	*c;
	char	*e;
	char	*p;
	char	**map;
	int		player_x;
	int		player_y;
	int		width;
	int		length;
	int		count2;
	int		nb;
}			t_data;

int		main(int argc, char *argv[]);

int		mlx_start(char **map);

int		end(char **map, t_data *data);

void	set_img(t_data *data, int x);

int		check_map(char **map);

int		nb_lines_gnl(char *argv[]);

int		check_map_recsqure(char **map);

int		check_map_char(char **map);

int		check_col(char **map);

int		check_line(char **map);

int		check_exit(char **map);

int		check_start(char **map);

int		check_collec(char **map);

int		find_p(char **map, int compare);

int		fill_around(char **map, int x, int y, int *count);

char	**allocate_and_init_map(int fd, char *argv[]);

char	**allocate_map(int nb_lines);

char	**read_map(int fd, char *argv[]);

int		final_check_map(char **map);

int		check_file(char *argv[], int argc);

int		ft_strncmp(const char *s1, const char *s2, size_t n);

int		ft_strlen(char *s);

void	free_split(char **tot);

char	*actual_line(char *buffer);

char	*next_line(char *buffer);

char	*read_file(int fd, char *buffer);

char	*get_next_line(int fd);

char	*ft_strjoin(char *s1, char *s2);

char	*ft_strchr(const char *s, int c);

void	ft_bzero(void *str, size_t n);

char	*ft_strcpy(char *dest, char *src);

char	*ft_strdup(const char *s);

void	move_top(char **map, t_data *data);

void	move_bottom(char **map, t_data *data);

void	move_right(char **map, t_data *data);

void	move_left(char **map, t_data *data);

void	set_player_position(char **map, t_data *data);

void	exit_pos(char **map, t_data *data, int x, int y);

void	putnbr_line(int n, int fd);

void	z(t_data *data, char *m, int x, int y);

void	ending_message(char **map, t_data *data);

#endif
