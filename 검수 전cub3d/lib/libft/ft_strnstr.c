/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:39:47 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:57:01 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	big_len;
	size_t	little_len;

	if (!*little)
		return ((char *)big);
	big_len = ft_strlen(big);
	little_len = ft_strlen(little);
	while (len >= little_len && big_len >= little_len && len > 0)
	{
		if (ft_strncmp(big, little, little_len) == 0)
			return ((char *)big);
		big++;
		big_len--;
		len--;
	}
	return (NULL);
}
