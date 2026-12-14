/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:44:46 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	check_outline(t_cub3d_data *cd)
{
	int	i;

	i = 0;
	while (cd->map[0][i] && cd->map[cd->map_size.y - 1][i])
	{
		if (cd->map[0][i] != '1' && cd->map[0][i] != ' ')
			return (1);
		if (cd->map[cd->map_size.y - 1][i] != '1'
			&& cd->map[cd->map_size.y - 1][i] != ' ')
			return (1);
		i++;
	}
	i = 0;
	while (cd->map[i])
	{
		if (cd->map[i][0] != '1' && cd->map[i][0] != ' ')
			return (1);
		if (cd->map[i][cd->map_size.x - 1] != '1'
			&& cd->map[i][cd->map_size.x - 1] != ' ')
			return (1);
		i++;
	}
	return (0);
}

int	check_neighbor(t_cub3d_data *cd, int row, int col)
{
	if (row < 0 || row >= cd->map_size.y)
		return (0);
	if (col < 0 || col >= cd->map_size.x)
		return (0);
	if (cd->map[row][col] != '1' && cd->map[row][col] != ' ')
		return (1);
	return (0);
}

int	check_around(t_cub3d_data *cd)
{
	int	i;
	int	j;

	i = 0;
	while (cd->map[i])
	{
		j = 0;
		while (cd->map[i][j])
		{
			if (cd->map[i][j] == ' ')
			{
				if (check_neighbor(cd, i - 1, j) == 1)
					return (1);
				if (check_neighbor(cd, i + 1, j) == 1)
					return (1);
				if (check_neighbor(cd, i, j - 1) == 1)
					return (1);
				if (check_neighbor(cd, i, j + 1) == 1)
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	test_valid_map(t_cub3d_data *cd)
{
	if (valid_char(cd->map) == 1)
		return (1);
	if (check_outline(cd) == 1)
		return (1);
	if (check_around(cd) == 1)
		return (1);
	if (if_blank_line(cd) == 1)
		return (1);
	return (0);
}
