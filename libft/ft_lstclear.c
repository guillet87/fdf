/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/21 01:16:07 by fguillet          #+#    #+#             */
/*   Updated: 2023/03/06 15:42:34 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*element;
	t_list	*tmp;

	if (lst && del)
	{
		element = *lst;
		while (element)
		{
			tmp = element;
			element = element->next;
			del(tmp->content);
			free(tmp);
		}
		*lst = NULL;
	}
}
