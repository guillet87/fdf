/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 22:20:10 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:27:48 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int	round_number(double num)
{
	double	a;

	a = num - (int)num;
	if (a > 0.5)
		return ((int)num + 1);
	else
		return ((int)num);
}

double	ft_max(double *x_step, double *y_step)
{
	double	max;

	if (fabs(*x_step) > fabs(*y_step))
		max = fabs(*x_step);
	else
		max = fabs(*y_step);
	*x_step /= max;
	*y_step /= max;
	return (*x_step * max);
}

void	isometric(t_fdf *data)
{
	data->projection_x = 0.866;
	data->projection_y = 0.5;
}

void	dimetric(t_fdf *data)
{
	data->projection_x = 0.966;
	data->projection_y = 0.259;
}
