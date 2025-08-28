/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/01 13:16:33 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:26:41 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	ft_drawing(t_fdf *data)
{
	data->img = mlx_new_image(data->mlx_ptr, W_WIDTH, W_HEIGHT);
	data->addr = mlx_get_data_addr(data->img, &(data->bpp), \
	&(data->line_length), &(data->endian));
	draw(data);
	mlx_put_image_to_window(data->mlx_ptr, data->mlx_win, data->img, 0, 0);
	mlx_string_put(data->mlx_ptr, data->mlx_win, 50, 50, 0xFFFFFF, \
	"TRANSLATION : GAUCHE / DROITE / HAUT / BAS");
	mlx_string_put(data->mlx_ptr, data->mlx_win, 50, 100, 0xFFFFFF, \
	"ZOOM : + / -");
	mlx_string_put(data->mlx_ptr, data->mlx_win, 50, 150, 0xFFFFFF, \
	"REDIMENSIONNEMENT HAUTEUR : + / - (PAD NUMERIQUE)");
	mlx_string_put(data->mlx_ptr, data->mlx_win, 50, 200, 0xFFFFFF, \
	"VUE DIMETRIQUE : D");
	mlx_string_put(data->mlx_ptr, data->mlx_win, 50, 250, 0xFFFFFF, \
	"VUE ISOMETRIQUE : I");
	mlx_destroy_image(data->mlx_ptr, data->img);
}

void	my_mlx_pixel_put(t_fdf *data, int x, int y, int color)
{
	char	*dst;

	if (x > 0 && y > 0 && x < W_WIDTH && y < W_HEIGHT)
	{
		dst = data->addr + (y * data->line_length + x * (data->bpp / 8));
		*(unsigned int *)dst = color;
	}
}

int	deal_key(int key, t_fdf *data)
{
	if (key == 65364)
		data->shift_y += 50;
	if (key == 65362)
		data->shift_y -= 50;
	if (key == 65361)
		data->shift_x -= 50;
	if (key == 65363)
		data->shift_x += 50;
	if (key == 61)
		data->zoom *= 1.2;
	if (key == 45)
		data->zoom *= 0.8;
	if (key == 100)
		dimetric(data);
	if (key == 105)
		isometric(data);
	if (key == 65307)
		close_window(data);
	if (key == 65451)
		data->scale *= 0.8;
	if (key == 65453)
		data->scale *= 1.2;
	ft_drawing(data);
	return (0);
}

int	close_window(t_fdf *data)
{
	int	i;

	i = 0;
	while (i < data->height)
	{
		free(data->z_matrix[i]);
		free(data->pre_color[i]);
		i++;
	}
	free(data->z_matrix);
	free(data->pre_color);
	mlx_destroy_window(data->mlx_ptr, data->mlx_win);
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	free(data);
	exit(0);
}

int	main(int ac, char **av)
{
	t_fdf	*data;

	data = malloc(sizeof(t_fdf));
	if (!data || ac != 2)
		return (0);
	data->top = 0;
	read_file(av[1], data);
	data->mlx_ptr = mlx_init();
	data->mlx_win = mlx_new_window(data->mlx_ptr, W_WIDTH, W_HEIGHT, "fdf");
	data->zoom = 2000 / (data->height + data->width);
	data->shift_x = data->height * data->zoom * 0.866 + 100;
	data->shift_y = W_HEIGHT - 0.5 * data->zoom * (data->height + data->width) \
	- 100;
	data->projection_x = 0.866;
	data->projection_y = 0.5;
	data->scale = 1;
	ft_drawing(data);
	mlx_key_hook(data->mlx_win, deal_key, data);
	mlx_hook(data->mlx_win, 17, 0L, close_window, data);
	mlx_loop(data->mlx_ptr);
}
