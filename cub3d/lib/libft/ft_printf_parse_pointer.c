/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_pointer.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:19:05 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 21:37:48 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_printf_parse_pointer(void *p)
{
	char	*s;
	int		ret;

	if (p == NULL)
		return (write(1, "(nil)", 5));
	s = ft_ulltohexa((unsigned long long)p);
	if (s == NULL)
		return (-1);
	write(1, "0x", 2);
	ret = 2 + write(1, s, ft_strlen(s));
	free(s);
	return (ret);
}
