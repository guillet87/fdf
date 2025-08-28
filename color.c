/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/17 18:22:44 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:25:35 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int	ft_color(t_color start, t_color end, double ratio)
{
	t_color	result;

	result.red = end.red + ((start.red - end.red) * ratio);
	result.green = end.green + ((start.green - end.green) * ratio);
	result.blue = end.blue + ((start.blue - end.blue) * ratio);
	return ((result.red * 65536) + (result.green * 256) + result.blue);
}

t_color	ft_color_positive(double ratio)
{
	t_color	result;
	t_color	white;
	t_color	red;

	white.red = 255;
	white.green = 255;
	white.blue = 255;
	red.red = 255;
	red.green = 0;
	red.blue = 0;
	result.red = 255;
	result.green = white.green + ((red.green - white.green) * ratio);
	result.blue = white.blue + ((red.blue - white.blue) * ratio);
	return (result);
}

t_color	ft_color_negative(double ratio)
{
	t_color	result;
	t_color	white;
	t_color	blue;

	white.red = 255;
	white.green = 255;
	white.blue = 255;
	blue.red = 0;
	blue.green = 0;
	blue.blue = 255;
	result.red = white.green + ((blue.green - white.green) * fabs(ratio));
	result.green = white.green + ((blue.green - white.green) * fabs(ratio));
	result.blue = 255;
	return (result);
}

t_color	ft_pre_color_2(double ratio)
{
	if (ratio < 0)
		return (ft_color_negative(ratio));
	else
		return (ft_color_positive(ratio));
}

void	ft_pre_color(t_fdf *data, t_point *start, t_point *end)
{
	if (start->point_color.red == 0 && start->point_color.green == 0 && \
	start->point_color.blue == 0)
	{
		if (data->top == 0 && start->z == 0)
		{
			start->point_color.red = 255;
			start->point_color.green = 255;
			start->point_color.blue = 255;
		}
		else
			start->point_color = ft_pre_color_2(start->z / data->top);
	}
	if (end->point_color.red == 0 && end->point_color.green == 0 && \
	end->point_color.blue == 0)
	{
		if (data->top == 0 && end->z == 0)
		{
			end->point_color.red = 255;
			end->point_color.green = 255;
			end->point_color.blue = 255;
		}
		else
			end->point_color = ft_pre_color_2(end->z / data->top);
	}
}
