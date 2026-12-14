/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_map_utils_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:45:12 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	situ_find_blank(char **map, int i)
{
	while (map[i])
	{
		if (skip(map[i]) != NULL)
			return (1);
		i++;
	}
	return (0);
}

int	if_blank_line(t_cub3d_data *cd)
{
	int	i;

	i = 0;
	while (cd->map[i])
	{
		if (skip(cd->map[i]) == NULL)
		{
			if (situ_find_blank(cd->map, i) == 1)
				return (1);
			else
				return (0);
		}
		i++;
	}
	return (0);
}

int	check_valid(char **map, int *cnt)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' && map[i][j] != 'N'
				&& map[i][j] != 'S' && map[i][j] != 'E' && map[i][j] != 'W'
				&& map[i][j] != ' ')
				return (1);
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
				(*cnt)++;
			if (*cnt > 1)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	valid_char(char **map)
{
	int	cnt;

	cnt = 0;
	if (check_valid(map, &cnt) == 1)
		return (1);
	if (cnt == 0)
		return (1);
	return (0);
}
