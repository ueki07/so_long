/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 18:13:48 by aguilleu          #+#    #+#             */
/*   Updated: 2025/03/07 19:15:11 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_right(char **map, t_data *data)
{
	int	x;
	int	y;

	x = data->player_x;
	y = data->player_y;
	if (map[x][y + 1] != '1')
	{
		if (map[x][y + 1] == 'C')
		{
			map[x][y + 1] = '0';
			data->count += 1;
		}
		if (map[x][y + 1] != 'E' || (map[x][y + 1] == 'E'
			&& data->count != data->count2))
		{
			z(data, data->p, y + 1, x);
			z(data, data->n, y, x);
		}
		else if (map[x][y + 1] == 'E' && (data->count == data->count2))
			ending_message(map, data);
		exit_pos(map, data, x, y + 1);
		putnbr_line(data->nb++, 1);
		data->player_y = y + 1;
	}
}

void	move_left(char **map, t_data *data)
{
	int	x;
	int	y;

	x = data->player_x;
	y = data->player_y;
	if (map[x][y - 1] != '1')
	{
		if (map[x][y - 1] == 'C')
		{
			map[x][y - 1] = '0';
			data->count += 1;
		}
		if (map[x][y - 1] != 'E' || (map[x][y - 1] == 'E'
			&& data->count != data->count2))
		{
			z(data, data->p, y - 1, x);
			z(data, data->n, y, x);
		}
		else if (map[x][y - 1] == 'E' && (data->count == data->count2))
			ending_message(map, data);
		exit_pos(map, data, x, y - 1);
		putnbr_line(data->nb++, 1);
		data->player_y = y - 1;
	}
}

void	move_top(char **map, t_data *data)
{
	int	x;
	int	y;

	x = data->player_x;
	y = data->player_y;
	if (map[x - 1][y] != '1')
	{
		if (map[x - 1][y] == 'C')
		{
			map [x - 1][y] = '0';
			data->count += 1;
		}
		if (map[x - 1][y] != 'E' || (map[x - 1][y] == 'E'
			&& data->count != data->count2))
		{
			z(data, data->p, y, x - 1);
			z(data, data->n, y, x);
		}
		else if (map[x - 1][y] == 'E' && (data->count == data->count2))
			ending_message(map, data);
		exit_pos(map, data, x - 1, y);
		putnbr_line(data->nb++, 1);
		data->player_x = x - 1;
	}
}

void	move_bottom(char **map, t_data *data)
{
	int	x;
	int	y;

	x = data->player_x;
	y = data->player_y;
	if (map[x + 1][y] != '1')
	{
		if (map[x + 1][y] == 'C')
		{
			map[x + 1][y] = '0';
			data->count += 1;
		}
		if (map[x + 1][y] != 'E' || (map[x + 1][y] == 'E'
			&& data->count != data->count2))
		{
			z(data, data->p, y, x + 1);
			z(data, data->n, y, x);
		}
		else if (map[x + 1][y] == 'E' && (data->count == data->count2))
			ending_message(map, data);
		exit_pos(map, data, x + 1, y);
		putnbr_line(data->nb++, 1);
		data->player_x = x + 1;
	}
}

void	set_player_position(char **map, t_data *data)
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
			{
				data->player_x = x;
				data->player_y = y;
				return ;
			}
			y++;
		}
		x++;
	}
}
