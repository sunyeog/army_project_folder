/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 14:51:12 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:02:15 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	uc_c;
	unsigned char	*ucptr_s;

	ucptr_s = (unsigned char *)s;
	uc_c = (unsigned char)c;
	while (n > 0)
	{
		*ucptr_s = uc_c;
		ucptr_s++;
		n--;
	}
	return (s);
}
