/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:36:58 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:36:40 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	c_c;
	char	*last;

	c_c = (char)c;
	last = NULL;
	while (*s)
	{
		if (*s == c_c)
			last = (char *)s;
		s++;
	}
	if (*s == c_c)
		last = (char *)s;
	return (last);
}
