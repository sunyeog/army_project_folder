/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 19:20:59 by jeonhan           #+#    #+#             */
/*   Updated: 2025/07/27 22:09:09 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	va_end_and_return(va_list *args, int ret)
{
	va_end(*args);
	return (ret);
}

int	parse_conversion(va_list *args, char conversion)
{
	if (conversion == 'c')
		return (ft_printf_parse_char(va_arg(*args, int)));
	else if (conversion == 's')
		return (ft_printf_parse_string(va_arg(*args, char *)));
	else if (conversion == 'p')
		return (ft_printf_parse_pointer(va_arg(*args, void *)));
	else if (conversion == 'd' || conversion == 'i')
		return (ft_printf_parse_integer(va_arg(*args, int)));
	else if (conversion == 'u')
		return (ft_printf_parse_u_integer(va_arg(*args, unsigned int)));
	else if (conversion == 'x')
		return (ft_printf_parse_hexa_lower(va_arg(*args, int)));
	else if (conversion == 'X')
		return (ft_printf_parse_hexa_upper(va_arg(*args, int)));
	else if (conversion == '%')
		return (ft_printf_parse_char('%'));
	else
		return (-1);
}

int	ft_printf(const char *string, ...)
{
	va_list	args;
	int		ret;
	int		write_size;
	size_t	i;

	va_start(args, string);
	ret = 0;
	i = 0;
	while (string[i] != '\0')
	{
		if (string[i] == '%')
		{
			write_size = parse_conversion(&args, string[i + 1]);
			if (write_size >= 0)
				i++;
		}
		else
			write_size = write(1, &string[i], 1);
		if (write_size < 0)
			return (va_end_and_return(&args, write_size));
		ret += write_size;
		i++;
	}
	return (va_end_and_return(&args, ret));
}
