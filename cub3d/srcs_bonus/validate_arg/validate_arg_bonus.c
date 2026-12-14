/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_arg_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 10:14:41 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/23 13:59:49 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "cub3d_defines_bonus.h"

static int	has_cub_extension(const char *path)
{
	static const char	*extension = ".cub";
	int					len;
	int					i;

	len = ft_strlen(path);
	if (len <= 4)
		return (FALSE);
	else if (path[len - 5] == '/')
		return (FALSE);
	i = 0;
	while (i < 4)
	{
		if (ft_tolower(path[len - 4 + i]) != extension[i])
			return (FALSE);
		i++;
	}
	return (TRUE);
}

t_result	validate_arg(int argc, char **argv)
{
	if (argc != 2)
	{
		print_error("Usage: ./cub3D <filename.cub>");
		return (FAIL);
	}
	if (has_cub_extension(argv[1]) == 0)
	{
		print_error("Invalid argument: file must have a .cub extension");
		return (FAIL);
	}
	return (SUCCESS);
}
