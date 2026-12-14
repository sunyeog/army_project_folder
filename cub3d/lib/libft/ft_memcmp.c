/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:38:43 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:40:49 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	unsigned char	*ucptr_s1;
	unsigned char	*ucptr_s2;

	ucptr_s1 = (unsigned char *)s1;
	ucptr_s2 = (unsigned char *)s2;
	while (n > 0)
	{
		if (*ucptr_s1 != *ucptr_s2)
			return ((int)(*ucptr_s1 - *ucptr_s2));
		ucptr_s1++;
		ucptr_s2++;
		n--;
	}
	return (0);
}
