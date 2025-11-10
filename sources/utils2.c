/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/05 15:19:16 by aguilleu          #+#    #+#             */
/*   Updated: 2025/03/05 15:33:20 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	exit_pos(char **map, t_data *data, int x, int y)
{
	int	a;
	int	b;
	int	c;
	int	d;

	a = x - 1;
	b = x + 1;
	c = y - 1;
	d = y + 1;
	if (map[a][y] == 'E')
		mlx_put_image_to_window(data->mlx, data->win, data->e, y * 64, a * 64);
	if (map[b][y] == 'E')
		mlx_put_image_to_window(data->mlx, data->win, data->e, y * 64, b * 64);
	if (map[x][c] == 'E')
		mlx_put_image_to_window(data->mlx, data->win, data->e, c * 64, x * 64);
	if (map[x][d] == 'E')
		mlx_put_image_to_window(data->mlx, data->win, data->e, d * 64, x * 64);
	if (map[x][y] == 'E')
		mlx_put_image_to_window(data->mlx, data->win, data->e, y * 64, x * 64);
}

char	*ft_strcpy(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i] && src[i] != '\n')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strdup(const char *s)
{
	char			*tmp;
	unsigned char	*str;
	int				i;

	i = 0;
	str = (unsigned char *)s;
	while (str[i])
		i++;
	tmp = malloc(sizeof(char) * i + 1);
	if (!tmp)
		return (NULL);
	tmp[i] = '\0';
	while (i >= 0)
	{
		tmp[i] = str[i];
		i--;
	}
	return (tmp);
}

void	free_split(char **tot)
{
	int	i;

	i = 0;
	if (!tot)
		return ;
	while (tot[i])
	{
		free(tot[i]);
		i++;
	}
	if (tot)
		free(tot);
}

char	**allocate_and_init_map(int fd, char *argv[])
{
	int		i;
	char	*line;
	char	**tab;

	i = 0;
	tab = allocate_map(nb_lines_gnl(argv));
	if (!tab)
		return (NULL);
	line = get_next_line(fd);
	if (!line)
	{
		free(tab);
		return (NULL);
	}
	tab[i] = malloc(sizeof(char) * (ft_strlen(line) + 1));
	if (!tab[i])
	{
		free(tab);
		free(line);
		return (NULL);
	}
	ft_strcpy(tab[i], line);
	free(line);
	return (tab);
}
