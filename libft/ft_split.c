/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 00:02:27 by fguillet          #+#    #+#             */
/*   Updated: 2023/02/19 21:35:38 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count_string(const char *s, char c)
{
	int	count;
	int	i;

	i = 0;
	count = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c)
			i++;
		if (s[i] != '\0')
			count++;
		while (s[i] != '\0' && s[i] != c)
			i++;
	}
	return (count);
}

static char	*ft_strdup_c(const char *s, char c)
{
	int		i;
	char	*dest;

	i = 0;
	while (s[i] != c && s[i] != '\0')
		i++;
	dest = malloc(sizeof(char) * (i + 1));
	if (dest == NULL)
		return (NULL);
	i = 0;
	while (s[i] != c && s[i] != '\0')
	{
		dest[i] = s[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	**ft_split(char const *s, char c)
{
	char	**tab;
	int		i;
	int		j;
	int		strings;

	i = 0;
	j = 0;
	if (!s)
		return (NULL);
	strings = ft_count_string(s, c);
	tab = malloc((strings + 1) * sizeof(char *));
	if (!tab)
		return (NULL);
	while (j < strings)
	{
		while (s[i] == c)
			i++;
		if (s[i] != '\0')
			tab[j] = ft_strdup_c(&s[i], c);
		while (s[i] != '\0' && s[i] != c)
			i++;
		j++;
	}
	tab[j] = 0;
	return (tab);
}
