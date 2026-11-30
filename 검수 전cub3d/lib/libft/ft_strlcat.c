/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:34:05 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 02:29:43 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	ret;
	size_t	len_dst;

	ret = ft_strlen(src);
	len_dst = ft_strlen(dst);
	if (size < len_dst)
		ret += size;
	else
		ret += len_dst;
	while (*dst && size > 0)
	{
		dst++;
		size--;
	}
	if (size == 0)
		return (ret);
	while (*src && size > 1)
	{
		*dst++ = *src++;
		size--;
	}
	*dst = '\0';
	return (ret);
}
