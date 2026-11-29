/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_hexa_upper.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:19:05 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 21:37:41 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_printf_parse_hexa_upper(int d)
{
	char	*s;
	int		i;
	int		ret;

	s = ft_uitohexa((unsigned int)d);
	if (s == NULL)
		return (-1);
	i = 0;
	while (s[i] != '\0')
	{
		s[i] = ft_toupper(s[i]);
		i++;
	}
	ret = write(1, s, ft_strlen(s));
	free(s);
	return (ret);
}
