/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:34:06 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 22:08:14 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static t_list	*ft_lstmapfail(t_list *lst, void (*del)(void *), \
void *content, t_list *node)
{
	if (content)
		del(content);
	if (node)
		ft_lstdelone(node, del);
	ft_lstclear(&lst, del);
	return (NULL);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_lst;
	t_list	*new_node;
	void	*new_content;
	t_list	*current;

	if (!lst || !f || !del)
		return (NULL);
	new_lst = NULL;
	while (lst)
	{
		new_content = f(lst -> content);
		new_node = ft_lstnew(new_content);
		if (!new_content || !new_node)
			return (ft_lstmapfail(new_lst, del, new_content, new_node));
		if (!new_lst)
			new_lst = new_node;
		else
			current -> next = new_node;
		current = new_node;
		lst = lst -> next;
	}
	return (new_lst);
}
