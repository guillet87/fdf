/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 22:13:17 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:14:35 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	ft_error_0(t_fdf *data)
{
	free(data);
	ft_putstr_fd("Fichier map vide\n", 2);
	exit (0);
}

void	ft_error_1(t_fdf *data, char *line, int fd)
{
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
	free(data);
	ft_putstr_fd("Toutes les lignes n'ont pas la meme taille\n", 2);
	exit(0);
}

void	ft_error_2(t_fdf *data, char *line, int fd)
{
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
	free(data);
	ft_putstr_fd("Rentrer au moins 2 points dans la map\n", 2);
	exit(0);
}

void	ft_error_3(t_fdf *data, char *line, char **tab, int fd)
{
	int	i;

	i = 0;
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
	while (i < data->height)
	{
		free(data->z_matrix[i]);
		free(data->pre_color[i]);
		i++;
	}
	free(data->z_matrix);
	free(data->pre_color);
	free(data);
	free_tab(tab);
	ft_putstr_fd("format donnees du fichier fdf invalide\n", 2);
	exit(0);
}
