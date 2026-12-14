/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 11:32:13 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 18:48:03 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_itoa(int n)
{
	long	l_n;
	char	buffer[12];
	size_t	idx;

	l_n = (long)n;
	if (l_n < 0)
		l_n = -l_n;
	buffer[11] = '\0';
	idx = 11;
	if (l_n == 0)
		buffer[--idx] = '0';
	while (l_n > 0)
	{
		buffer[--idx] = '0' + (l_n % 10);
		l_n /= 10;
	}
	if (n < 0)
		buffer[--idx] = '-';
	return (ft_strdup(&buffer[idx]));
}
