/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checking.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/05 17:17:58 by aguilleu          #+#    #+#             */
/*   Updated: 2025/03/05 17:47:42 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_map(char **map)
{
	if (!check_map_recsqure(map))
		return (0);
	if (!check_map_char(map))
		return (0);
	if (!check_col(map))
	{
		write(2, "Error\nFirst and last map lines need to be walls\n", 48);
		return (0);
	}
	if (!check_line(map))
		return (0);
	if (!check_exit(map))
	{
		write(2, "Error\nNo or too many exit\n", 26);
		return (0);
	}
	if (!check_start(map))
	{
		write(2, "Error\nNo or too many start\n", 27);
		return (0);
	}
	if (!check_collec(map))
		return (0);
	return (1);
}

int	check_map_recsqure(char **map)
{
	int	x;
	int	a;

	x = 0;
	a = 0;
	while (map[x])
	{
		x++;
		a++;
	}
	x = 0;
	while (a > 1)
	{
		if (ft_strlen(map[x]) != ft_strlen(map[x + 1]))
		{
			write(2, "Error\nMap has to be square or rectangle\n", 39);
			return (0);
		}
		x++;
		a--;
	}
	return (1);
}

int	check_map_char(char **map)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (map[x])
	{
		while (map[x][y])
		{
			if (!ft_strchr("01EPC", map[x][y]))
			{
				write(2, "Error\nWrong characters in map.ber\n", 33);
				return (0);
			}
			y++;
		}
		x++;
		y = 0;
	}
	return (1);
}

int	check_col(char **map)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (map[0][y])
	{
		if (map[0][y] != '1')
			return (0);
		y++;
	}
	while (map[x])
		x++;
	y = 0;
	while (map[x - 1][y])
	{
		if (map[x - 1][y] != '1')
			return (0);
		y++;
	}
	return (1);
}

int	check_line(char **map)
{
	int	x;
	int	y;
	int	max;

	x = 0;
	y = 0;
	max = ft_strlen(map[x]) - 1;
	while (map[x])
	{
		if (map[x][0] != '1' || map[x][max] != '1')
		{
			write(2, "Error\nFirst and last columns need to be 1\n", 42);
			return (0);
		}
		x++;
	}
	return (1);
}
