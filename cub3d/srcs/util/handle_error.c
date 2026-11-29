/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 10:31:45 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/17 11:51:45 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	print_error(const char *err_msg)
{
	(void)write(STDERR_FILENO, "Error\n", 6);
	if (err_msg != NULL)
	{
		(void)write(STDERR_FILENO, err_msg, ft_strlen(err_msg));
		(void)write(STDERR_FILENO, "\n", 1);
	}
}

void	print_system_error(const char *err_msg)
{
	(void)write(STDERR_FILENO, "Error\n", 6);
	perror(err_msg);
}

t_result	fail_with_error(t_bool is_sys_error, char *err_msg)
{
	if (is_sys_error)
		print_system_error(err_msg);
	else
		print_error(err_msg);
	return (FAIL);
}
