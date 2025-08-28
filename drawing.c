/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/17 18:21:49 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:21:49 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	sub_bresenham(t_point *sta, t_point *end, t_fdf *data)
{
	sta->point_color.red = data->pre_color[(int)sta->y][(int)sta->x].red;
	end->point_color.red = data->pre_color[(int)end->y][(int)end->x].red;
	sta->point_color.green = data->pre_color[(int)sta->y][(int)sta->x].green;
	end->point_color.green = data->pre_color[(int)end->y][(int)end->x].green;
	sta->point_color.blue = data->pre_color[(int)sta->y][(int)sta->x].blue;
	end->point_color.blue = data->pre_color[(int)end->y][(int)end->x].blue;
}

void	bresenham(t_point start, t_point end, t_fdf *data)
{
	double	x_step;
	double	y_step;
	double	max;
	t_point	p1;
	t_point	p2;

	p1.x = data->projection_x * (start.x - start.y) * data->zoom;
	p1.y = (data->projection_y * (start.x + start.y) \
	- start.z / data->scale) * data->zoom;
	p2.x = data->projection_x * (end.x - end.y) * data->zoom;
	p2.y = (data->projection_y * (end.x + end.y) \
	- end.z / data->scale) * data->zoom;
	x_step = p2.x - p1.x;
	y_step = p2.y - p1.y;
	sub_bresenham(&start, &end, data);
	ft_pre_color(data, &start, &end);
	max = ft_max(&x_step, &y_step);
	while ((int)(p2.x - p1.x) || (int)(p2.y - p1.y))
	{
		my_mlx_pixel_put(data, round_number(p1.x + data->shift_x), \
		round_number(p1.y + data->shift_y), ft_color(start.point_color, \
		end.point_color, (p2.x - p1.x) / max));
		p1.x += x_step;
		p1.y += y_step;
	}
}

void	draw_horizontal(t_fdf *data)
{
	t_point	start;
	t_point	end_right;

	start.y = 0;
	while (start.y < data->height)
	{
		start.x = 0;
		end_right.y = start.y;
		while (start.x < data->width - 1)
		{
			end_right.x = start.x + 1;
			start.z = data->z_matrix[(int)start.y][(int)start.x];
			end_right.z = data->z_matrix[(int)end_right.y][(int)end_right.x];
			bresenham(start, end_right, data);
			start.x++;
		}
		start.y++;
	}
}

void	draw_vertical(t_fdf *data)
{
	t_point	start;
	t_point	end_bottom;

	start.x = 0;
	while (start.x < data->width)
	{
		start.y = 0;
		end_bottom.x = start.x;
		while (start.y < data->height - 1)
		{
			end_bottom.y = start.y + 1;
			start.z = data->z_matrix[(int)start.y][(int)start.x];
			end_bottom.z = data->z_matrix[(int)end_bottom.y][(int)end_bottom.x];
			bresenham(start, end_bottom, data);
			start.y++;
		}
		start.x++;
	}
}

void	draw(t_fdf *data)
{
	draw_horizontal(data);
	draw_vertical(data);
}
