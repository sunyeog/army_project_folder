/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:32:32 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:09:52 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char	*ucptr_dest;
	unsigned char	*ucptr_src;

	if (dest == src || n == 0)
		return (dest);
	ucptr_dest = (unsigned char *)dest;
	ucptr_src = (unsigned char *)src;
	while (n > 0)
	{
		*ucptr_dest++ = *ucptr_src++;
		n--;
	}
	return (dest);
}
