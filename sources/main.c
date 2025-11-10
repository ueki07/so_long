/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/24 14:18:36 by aguilleu          #+#    #+#             */
/*   Updated: 2025/02/24 14:18:38 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_file(char *argv[], int argc)
{
	char	*check;

	if (argc != 2)
	{
		write(2, "Wrong number of arguments\n", 26);
		exit(1);
	}
	check = argv[1] + (ft_strlen(argv[1]) - 4);
	if (ft_strncmp(check, ".ber", 4) != 0)
	{
		write(2, "Wrong extension\n", 16);
		exit (1);
	}
	return (1);
}

void	set_img(t_data *data, int x)
{
	int	img_width;
	int	img_height;

	img_height = 64;
	img_width = 64;
	data->nb = 0;
	data->width = x * 64;
	data->n = mlx_xpm_file_to_image(data->mlx, "textures/none.xpm",
			&img_width, &img_height);
	data->w = mlx_xpm_file_to_image(data->mlx, "textures/wall.xpm",
			&img_width, &img_height);
	data->c = mlx_xpm_file_to_image(data->mlx, "textures/collec.xpm",
			&img_width, &img_height);
	data->e = mlx_xpm_file_to_image(data->mlx, "textures/exit.xpm",
			&img_width, &img_height);
	data->p = mlx_xpm_file_to_image(data->mlx, "textures/player.xpm",
			&img_width, &img_height);
}

int	main(int argc, char *argv[])
{
	int		fd;
	char	**map;

	check_file(argv, argc);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		write(0, "Invalid fd\n", 11);
		exit(1);
	}
	map = read_map(fd, argv);
	if (!map)
	{
		write(2, "Error map\n", 10);
		close (fd);
		return (1);
	}
	if (!(final_check_map(map)))
		return (0);
	mlx_start(map);
	free_split(map);
	close(fd);
	return (0);
}
