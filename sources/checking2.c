/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checking2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 17:41:53 by aguilleu          #+#    #+#             */
/*   Updated: 2025/03/06 18:05:22 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_exit(char **map)
{
	int	x;
	int	y;
	int	exit;

	x = 0;
	y = 0;
	exit = 0;
	while (map[x])
	{
		while (map[x][y])
		{
			if (map[x][y] == 'E' && exit == 1)
				return (0);
			if (map[x][y] == 'E')
				exit = 1;
			y++;
		}
		x++;
		y = 0;
	}
	if (exit == 0)
		return (0);
	return (1);
}

int	check_start(char **map)
{
	int	x;
	int	y;
	int	start;

	x = 0;
	y = 0;
	start = 0;
	while (map[x])
	{
		while (map[x][y])
		{
			if (map[x][y] == 'P' && start == 1)
				return (0);
			if (map[x][y] == 'P')
				start = 1;
			y++;
		}
		x++;
		y = 0;
	}
	if (start == 0)
		return (0);
	return (1);
}

int	check_collec(char **map)
{
	int	x;
	int	y;
	int	count;

	x = 0;
	y = 0;
	count = 0;
	while (map[x])
	{
		while (map[x][y])
		{
			if (map[x][y] == 'C')
				count++;
			y++;
		}
		x++;
		y = 0;
	}
	if (count == 0)
	{
		write(2, "Error\nNo collectibles\n", 22);
		return (0);
	}
	return (count);
}
