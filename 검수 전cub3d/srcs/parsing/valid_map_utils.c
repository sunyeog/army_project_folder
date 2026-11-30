/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_map_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 21:54:13 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	situ_find_blank(char **map, int i)
{
	while (map[i])
	{
		if (skip(map[i]) != NULL) // 줄이 안비어있으면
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
				&& map[i][j] != ' ')//비허용문자 들어왔을경우
				return (1);
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')//플레이어 카운트
				(*cnt)++;
			if (*cnt > 1) //플레이어가 한명이 아닐경우 에러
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
		return (1);//플레이어 없음
	return (0);
}
