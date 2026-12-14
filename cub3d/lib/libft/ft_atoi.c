/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 15:40:27 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 03:05:03 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	char	*c_nptr;
	long	ret;
	long	sign;

	c_nptr = (char *)nptr;
	ret = 0;
	sign = 1;
	while (ft_strchr(" \f\n\r\t\v", (int)*c_nptr) && *c_nptr != '\0')
		c_nptr++;
	if (ft_strchr("+-", (int)*c_nptr) && *c_nptr != '\0')
	{
		if (*c_nptr == '-')
			sign = -1;
		c_nptr++;
	}
	while (ft_isdigit(*c_nptr))
	{
		ret = ret * 10 + (long)(*c_nptr - '0');
		if (sign == 1 && ret < 0)
			return (-1);
		else if (sign == -1 && (-ret) > 0)
			return (0);
		c_nptr++;
	}
	return ((int)(ret * sign));
}
