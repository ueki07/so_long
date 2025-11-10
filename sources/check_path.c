/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_path.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 11:56:26 by aguilleu          #+#    #+#             */
/*   Updated: 2025/03/07 13:01:48 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	fill_around(char **map, int x, int y, int *count)
{
	if (map[x][y] == 'C' || map[x][y] == 'E')
		count[0] += 1;
	map[x][y] = 'T';
	if (map[x][y + 1] != '1' && map[x][y + 1] != 'T')
		fill_around(map, x, y + 1, count);
	if (map[x][y - 1] != '1' && map[x][y - 1] != 'T')
		fill_around(map, x, y - 1, count);
	if (map[x + 1][y] != '1' && map[x + 1][y] != 'T')
		fill_around(map, x + 1, y, count);
	if (map[x - 1][y] != '1' && map[x - 1][y] != 'T')
		fill_around(map, x - 1, y, count);
	return (*count);
}

char	**copy_map(char **map)
{
	int		x;
	char	**temp_map;

	x = 0;
	while (map[x])
		x++;
	temp_map = malloc(sizeof(char *) * (x + 1));
	if (!temp_map)
		return (NULL);
	x = 0;
	while (map[x])
	{
		temp_map[x] = ft_strdup(map[x]);
		if (!temp_map[x])
		{
			free_split(temp_map);
			return (NULL);
		}
		x++;
	}
	temp_map[x] = NULL;
	return (temp_map);
}

int	search_p(char **temp_map, int *x, int *y)
{
	while (temp_map[*x])
	{
		*y = 0;
		while (temp_map[*x][*y])
		{
			if (temp_map[*x][*y] == 'P')
				return (1);
			(*y)++;
		}
		(*x)++;
	}
	return (0);
}

int	find_p(char **map, int compare)
{
	int		x;
	int		y;
	int		count;
	char	**temp_map;

	x = 0;
	y = 0;
	count = 0;
	temp_map = copy_map(map);
	if (!temp_map)
		return (0);
	if (!search_p(temp_map, &x, &y))
	{
		free_split(temp_map);
		return (1);
	}
	if (fill_around(temp_map, x, y, &count) != compare)
	{
		write(2, "Error\nExit stuck or not enough collectible\n", 43);
		free_split(temp_map);
		return (0);
	}
	free_split(temp_map);
	return (1);
}
