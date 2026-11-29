/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_hexa_lower.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:19:05 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 21:37:37 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_printf_parse_hexa_lower(int d)
{
	char	*s;
	int		ret;

	s = ft_uitohexa((unsigned int)d);
	if (s == NULL)
		return (-1);
	ret = write(1, s, ft_strlen(s));
	free(s);
	return (ret);
}
