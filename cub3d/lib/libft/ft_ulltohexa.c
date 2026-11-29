/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ulltohexa.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 21:17:57 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 21:38:06 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_ulltohexa(unsigned long long n)
{
	char	buffer[17];
	size_t	idx;
	char	*base;

	base = "0123456789abcdef";
	buffer[16] = '\0';
	idx = 16;
	if (n == 0)
		buffer[--idx] = '0';
	while (n > 0)
	{
		buffer[--idx] = base[n % 16];
		n /= 16;
	}
	return (ft_strdup(&buffer[idx]));
}
