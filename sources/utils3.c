/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aguilleu <aguilleu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 14:46:51 by aguilleu          #+#    #+#             */
/*   Updated: 2025/03/10 14:48:27 by aguilleu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	st_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

void	ft_putnbr_fd(int n, int fd)
{
	char	nb;

	if (fd == -1)
		return ;
	if (n == -2147483648)
		write(fd, "-2147483648", 11);
	else
	{
		if (n < 0)
		{
			st_putchar_fd('-', fd);
			n = n * -1;
		}
		if (n >= 10)
		{
			ft_putnbr_fd(n / 10, fd);
			ft_putnbr_fd(n % 10, fd);
		}
		else
		{
			nb = n + '0';
			st_putchar_fd(nb, fd);
		}
	}
}

void	putnbr_line(int n, int fd)
{
	ft_putnbr_fd(n, fd);
	write(1, "\n", 1);
}

void	z(t_data *data, char *m, int y, int x)
{
	mlx_put_image_to_window(data->mlx, data->win, m, y * 64, x * 64);
}

void	ending_message(char **map, t_data *data)
{
	write(1, "GGWP! You won!\n", 15);
	end(map, data);
}
