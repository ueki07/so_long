/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_mlx.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 19:25:03 by aguilleu          #+#    #+#             */
/*   Updated: 2025/06/26 15:39:09 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	set_map(char **map, t_data *data)
{
	int	x;
	int	y;

	x = 0;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
		{
			if (map[x][y] == 'P')
				z(data, data->p, y, x);
			if (map[x][y] == 'C')
				z(data, data->c, y, x);
			if (map[x][y] == '1')
				z(data, data->w, y, x);
			if (map[x][y] == '0')
				z(data, data->n, y, x);
			if (map[x][y] == 'E')
				z(data, data->e, y, x);
			y++;
		}
		x++;
	}
}

int	end(char **map, t_data *data)
{
	int	i;

	i = 0;
	free_split(map);
	mlx_destroy_image(data->mlx, data->w);
	mlx_destroy_image(data->mlx, data->n);
	mlx_destroy_image(data->mlx, data->e);
	mlx_destroy_image(data->mlx, data->p);
	mlx_destroy_image(data->mlx, data->c);
	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
	exit(0);
}

int	test(t_data *data)
{
	int	i;

	i = 0;
	free_split(data->map);
	mlx_destroy_image(data->mlx, data->w);
	mlx_destroy_image(data->mlx, data->n);
	mlx_destroy_image(data->mlx, data->e);
	mlx_destroy_image(data->mlx, data->p);
	mlx_destroy_image(data->mlx, data->c);
	mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
	exit(0);
}

int	handle_keys(int keys, t_data *data)
{
	if (keys == XK_Escape)
		end(data->map, data);
	if (keys == XK_w)
		move_top(data->map, data);
	if (keys == XK_d)
		move_right(data->map, data);
	if (keys == XK_a)
		move_left(data->map, data);
	if (keys == XK_s)
		move_bottom(data->map, data);
	return (0);
}

int	mlx_start(char **map)
{
	t_data	data;
	int		x;

	x = 0;
	data.length = ft_strlen(map[0]) * 64;
	while (map[x])
		x++;
	data.count2 = check_collec(map);
	data.mlx = mlx_init();
	data.count = 0;
	if (!data.mlx)
	{
		perror("MLX Initialization failed\n");
		free(data.mlx);
		return (0);
	}
	set_img(&data, x);
	data.map = map;
	set_player_position(map, &data);
	data.win = mlx_new_window(data.mlx, data.length, data.width, "so_long");
	set_map(map, &data);
	mlx_key_hook(data.win, handle_keys, &data);
	mlx_hook(data.win, 17, 1L << 2, test, &data);
	mlx_loop(data.mlx);
	return (1);
}
