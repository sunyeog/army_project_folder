/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:33:14 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:21:04 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char	*ucptr_dest;
	unsigned char	*ucptr_src;
	size_t			delta;

	if (dest == src || n == 0)
		return (dest);
	ucptr_dest = (unsigned char *)dest;
	ucptr_src = (unsigned char *)src;
	delta = 1;
	if (ucptr_dest > ucptr_src)
	{
		delta = -1;
		ucptr_dest = ucptr_dest + n - 1;
		ucptr_src = ucptr_src + n - 1;
	}
	while (n > 0)
	{
		*ucptr_dest = *ucptr_src;
		ucptr_dest += delta;
		ucptr_src += delta;
		n--;
	}
	return (dest);
}
