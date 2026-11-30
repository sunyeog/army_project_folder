/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_uitohexa.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 21:17:57 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 21:38:03 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_uitohexa(unsigned int n)
{
	char	buffer[9];
	size_t	idx;
	char	*base;

	base = "0123456789abcdef";
	buffer[8] = '\0';
	idx = 8;
	if (n == 0)
		buffer[--idx] = '0';
	while (n > 0)
	{
		buffer[--idx] = base[n % 16];
		n /= 16;
	}
	return (ft_strdup(&buffer[idx]));
}
