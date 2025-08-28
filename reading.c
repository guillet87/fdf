/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reading.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/17 18:22:04 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:24:48 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

int	get_height(char *file_name, t_fdf *data)
{
	int		fd;
	int		height;
	char	*line;

	height = 0;
	fd = open(file_name, O_RDONLY);
	if (fd == -1)
	{
		free(data);
		exit(0);
	}
	line = get_next_line(fd);
	if (line == NULL)
		ft_error_0(data);
	while (line)
	{
		height++;
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	close(fd);
	return (height);
}

int	get_width_2(char *line)
{
	int		i;
	int		width;

	i = 0;
	width = 0;
	while (line[i] != '\n' && line[i] != '\0')
	{
		while (line[i] == ' ' || line[i] == '\t')
			i++;
		if (checker(line, i) == 0)
			break ;
		while (line[i] != 32 && line[i] != 9 && line[i] != 13 && line[i] != 0)
			i++;
		width++;
	}
	return (width);
}

int	get_width(char *file_name, t_fdf *data)
{
	int		fd;
	int		width;
	char	*line;

	fd = open(file_name, O_RDONLY);
	line = get_next_line(fd);
	width = get_width_2(line);
	if (width < 2)
		ft_error_2(data, line, fd);
	while (line)
	{
		if (ft_check_width(line, width) == 1)
			ft_error_1(data, line, fd);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (width);
}

void	fill_matrix(t_fdf *data, int fd)
{
	int		i;
	int		j;
	char	*line;
	char	**tab;

	i = 0;
	while (i < data->height)
	{
		j = 0;
		line = get_next_line(fd);
		tab = ft_split(line, ' ');
		while (j < data->width)
		{
			data->z_matrix[i][j] = ft_get_height_and_color(tab[j], \
			&(data->pre_color[i][j]));
			if (data->z_matrix[i][j] > data->top)
				data->top = data->z_matrix[i][j];
			if (data->z_matrix[i][j] == -2147483640)
				ft_error_3(data, line, tab, fd);
			j++;
		}
		i = ft_caca(tab, line, i);
	}
	while (line)
		line = get_next_line(fd);
}

void	read_file(char *file_name, t_fdf *data)
{
	int		i;
	int		fd;

	i = 0;
	data->height = get_height(file_name, data);
	data->width = get_width(file_name, data);
	data->z_matrix = (int **)malloc(sizeof(int *) * (data->height));
	while (i < data->height)
	{
		data->z_matrix[i] = (int *)malloc(sizeof(int) * data->width);
		i++;
	}
	i = 0;
	data->pre_color = (t_color **)malloc(sizeof(t_color *) * (data->height));
	while (i < data->height)
	{
		data->pre_color[i] = (t_color *)malloc(sizeof(t_color) * data->width);
		i++;
	}
	ft_init_2(data);
	fd = open(file_name, O_RDONLY);
	if (fd == -1)
		exit(0);
	fill_matrix(data, fd);
	close(fd);
}
