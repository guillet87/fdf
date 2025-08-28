/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/24 22:17:59 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:18:46 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		free (tab[i]);
		i++;
	}
	free(tab);
}

int	is_in_the_base(char c, char *base_1, char *base_2)
{
	int	i;
	int	j;

	i = 0;
	while (base_1[i] != c && base_1[i] != '\0')
		i++;
	if (base_1[i] == '\0')
	{
		j = 0;
		while (base_2[j] != c && base_2[j] != '\0')
			j++;
	}
	if (i == 16 && j == 16)
	{
		ft_putstr_fd("code couleur hexa invalide\n", 2);
		exit(0);
	}
	else if (base_1[i] == '\0')
		return (j);
	else
		return (i);
}

void	ft_atoi_base_modified(char	*tab, t_color *color)
{
	int				i;
	int				j;
	unsigned char	nb;
	int				k;

	i = 0;
	while (tab[i] != '\0')
	{
		k = ft_strlen(&tab[i]);
		nb = 0;
		j = 2;
		while (j-- > 0)
		{
			nb = nb * 16 + is_in_the_base(tab[i], "0123456789ABCDEF", \
			"0123456789abcdef");
			i++;
		}
		if (k == 2)
			color->blue = nb;
		else if (k == 4)
			color->green = nb;
		else if (k == 6)
			color->red = nb;
	}
	free(tab);
}

int	ft_get_height_and_color(char *str, t_color *color)
{
	int	n;
	int	sign;
	int	nb;

	n = 0;
	sign = 1;
	nb = 0;
	if (str[n] == '-' || str[n] == '+')
	{
		if (str[n] == '-')
			sign *= -1;
		n++;
	}
	while (str[n] >= '0' && str[n] <= '9')
		nb = str[n++] - 48 + nb * 10;
	if (str[n] == ',' && str[n + 1] == '0' && \
	(str[n + 2] == 'x' || str[n + 2] == 'X'))
	{
		n += 3;
		ft_atoi_base_modified(ft_strcpy_modified(&str[n]), color);
	}
	else if (str[n] != ' ' && str[n] != '\n' && str[n] != '\0')
		return (-2147483640);
	return (sign * nb);
}

int	ft_check_width(char *line, int width)
{
	int		i;
	int		width_2;

	if (line)
	{
		i = 0;
		width_2 = 0;
		while (line[i] != '\n' && line[i] != '\0')
		{
			while (line[i] == ' ' || line[i] == '\t')
				i++;
			if (checker(line, i) == 0)
				break ;
			while (line[i] != 32 && line[i] != 9 && line[i] != 13 && \
			line[i] != 0)
				i++;
			width_2++;
		}
		if (width_2 != width)
			return (1);
	}
	return (0);
}
