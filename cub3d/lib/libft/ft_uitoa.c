/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_uitoa.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 21:43:04 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 21:38:01 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_uitoa(unsigned int n)
{
	unsigned long	l_n;
	char			buffer[11];
	size_t			idx;

	l_n = (unsigned long) n;
	buffer[10] = '\0';
	idx = 10;
	if (l_n == 0)
		buffer[--idx] = '0';
	while (l_n > 0)
	{
		buffer[--idx] = '0' + (l_n % 10);
		l_n /= 10;
	}
	return (ft_strdup(&buffer[idx]));
}
