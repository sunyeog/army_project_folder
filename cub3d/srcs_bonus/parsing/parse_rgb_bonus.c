/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rgb_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:43:52 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	fill_null(char *ptr)
{
	int	i;

	i = 0;
	while (ptr[i] && ptr[i] != '\n' && ptr[i] != ' ')
		i++;
	if (skip(&ptr[i]) != NULL)
		return (1);
	if (ptr[i] == '\n' || ptr[i] == ' ')
		ptr[i] = '\0';
	return (0);
}

int	check_rgb(char **ptr)
{
	int	res;
	int	cnt;

	cnt = 0;
	res = 0;
	while (**ptr >= '0' && **ptr <= '9')
	{
		res = res * 10 + (**ptr - '0');
		if (res > 255)
			return (-1);
		(*ptr)++;
		cnt++;
	}
	if (cnt == 0)
		return (-1);
	return (res);
}

int	fill_rgb(char **ptr, int tmp, t_cub3d_data *cd)
{
	t_color	color;
	int		i;
	int		res[3];

	i = 0;
	while (i < 3)
	{
		res[2 - i] = check_rgb(ptr);
		if (res[2 - i] == -1)
			return (1);
		if ((2 - i != 0 && **ptr != ',') || (2 - i == 0 && **ptr != '\0'))
			return (1);
		if (2 - i != 0)
			(*ptr)++;
		i++;
	}
	color.i = 0;
	color.c[0] = res[0];
	color.c[1] = res[1];
	color.c[2] = res[2];
	if (tmp == 4)
		cd->color_floor = color.i;
	if (tmp == 5)
		cd->color_ceiling = color.i;
	return (0);
}
