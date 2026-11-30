/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:38:01 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:40:13 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*ucptr_s;
	unsigned char	uc_c;

	ucptr_s = (unsigned char *)s;
	uc_c = (unsigned char)c;
	while (n > 0)
	{
		if (*ucptr_s == uc_c)
			return ((void *)ucptr_s);
		ucptr_s++;
		n--;
	}
	return (NULL);
}
