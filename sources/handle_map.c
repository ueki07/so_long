/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 15:41:59 by aguilleu          #+#    #+#             */
/*   Updated: 2025/02/27 16:41:39 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	nb_lines_gnl(char *argv[])
{
	int		nb;
	char	*line;
	int		fd;

	nb = 1;
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		write(2, "Invalid fd\n", 11);
		exit(1);
	}
	line = get_next_line(fd);
	while (line)
	{
		nb++;
		free(line);
		line = get_next_line(fd);
	}
	close (fd);
	return (nb);
}

char	**allocate_map(int nb_lines)
{
	char	**tab;

	tab = malloc(sizeof(char *) * (nb_lines + 1));
	if (!tab)
		return (NULL);
	return (tab);
}

char	**read_map(int fd, char *argv[])
{
	int		i;
	char	*line;
	char	**tab;

	i = 1;
	tab = allocate_and_init_map(fd, argv);
	if (!tab)
		return (NULL);
	line = get_next_line(fd);
	while (line != NULL)
	{
		tab[i] = malloc(sizeof(char) * (ft_strlen(line) + 1));
		if (!tab[i])
		{
			free_split(tab);
			free(line);
			return (NULL);
		}
		ft_strcpy(tab[i], line);
		free(line);
		line = get_next_line(fd);
		i++;
	}
	tab[i] = NULL;
	return (tab);
}

int	final_check_map(char **map)
{
	int	i;

	i = 0;
	if (check_map(map) != 1)
	{
		free_split(map);
		return (0);
	}
	if (!find_p(map, check_collec(map) + 1))
	{
		free_split(map);
		return (0);
	}
	return (1);
}
