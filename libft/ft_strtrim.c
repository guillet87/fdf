/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/12 18:42:47 by fguillet          #+#    #+#             */
/*   Updated: 2023/02/19 21:17:25 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	is_in_set(char c, char const *set)
{
	while (*set != '\0')
	{
		if (*set == c)
			return (1);
		set++;
	}
	return (0);
}

static char	*ft_zermi(void)
{
	char	*p;

	p = malloc(1);
	if (!p)
		return (NULL);
	p[0] = '\0';
	return (p);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		i;
	int		j;
	char	*ptr;

	j = 0;
	if (!s1)
		return (NULL);
	while (is_in_set(s1[j], set))
		j++;
	i = ft_strlen(s1);
	if (i == j)
		return (ft_zermi());
	i--;
	while (is_in_set(s1[i], set) && i > 0)
		i--;
	ptr = malloc((i - j + 2) * sizeof(char));
	if (!ptr)
		return (NULL);
	ft_strlcpy(ptr, &s1[j], i - j + 2);
	return (ptr);
}
