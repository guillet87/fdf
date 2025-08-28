/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/11 20:55:40 by fguillet          #+#    #+#             */
/*   Updated: 2023/03/06 15:44:39 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	int		max;

	max = size * nmemb;
	if (nmemb == 0 || size == 0)
		return (malloc(0));
	if (max / nmemb != size)
		return (NULL);
	ptr = malloc(max);
	if (!ptr)
		return (NULL);
	ptr = ft_memset(ptr, 0, max);
	return (ptr);
}
