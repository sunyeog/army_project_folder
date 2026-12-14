/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_error_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 10:31:45 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/30 16:52:14 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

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
