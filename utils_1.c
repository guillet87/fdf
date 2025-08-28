/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 22:15:26 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:16:37 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	ft_init_2(t_fdf *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->height)
	{
		j = 0;
		while (j < data->width)
		{
			data->z_matrix[i][j] = 0;
			data->pre_color[i][j].red = 0;
			data->pre_color[i][j].green = 0;
			data->pre_color[i][j].blue = 0;
			j++;
		}
		i++;
	}
}

int	checker(char *line, int i)
{
	while (line[i] != '\n' && line[i] != '\0')
	{
		if (line[i] != ' ' && line[i] != '\t')
			return (1);
		i++;
	}
	return (0);
}

void	ft_init(int *w, int *i)
{
	*w = 0;
	*i = 0;
}

int	ft_caca(char **tab, char *line, int i)
{
	free_tab(tab);
	free (line);
	return (++i);
}

char	*ft_strcpy_modified(char *str)
{
	char	*copy;
	int		i;

	i = 0;
	copy = malloc(sizeof(char) * ft_strlen(str) + 1);
	while (str[i] != '\0' && str[i] != '\n')
	{
		copy[i] = str[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}
