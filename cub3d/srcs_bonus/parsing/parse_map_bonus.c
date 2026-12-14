/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:43:35 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	fill_map(char **map, char **arr, int index, int col)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (arr[index][j] && arr[index][j] != '\n')
		{
			map[i][j] = arr[index][j];
			j++;
		}
		while (j < col)
		{
			map[i][j] = ' ';
			j++;
		}
		index++;
		i++;
	}
}

int	fill_line(char **map, int i, int col)
{
	char	*line;

	line = (char *)malloc(sizeof(char) * (col + 1));
	map[i] = line;
	if (line == NULL)
	{
		str_arr_free(map);
		return (1);
	}
	line[col] = '\0';
	i++;
	return (0);
}

char	**make_map(char **arr, int index)
{
	int		row;
	int		col;
	int		i;
	char	**map;

	i = 0;
	row = find_row_len(arr, index);
	col = find_longest_len(arr, index);
	map = (char **)malloc(sizeof(char *) * (row + 1));
	if (map == NULL)
		return (NULL);
	while (i < row)
	{
		if (fill_line(map, i, col) == 1)
			return (NULL);
		i++;
	}
	map[i] = NULL;
	fill_map(map, arr, index, col);
	return (map);
}

void	set_dir(t_cub3d_data *cd, char c)
{
	cd->player_dir = (t_vector2){0, 0};
	if (c == 'N')
		cd->player_dir.y = -1;
	else if (c == 'S')
		cd->player_dir.y = 1;
	else if (c == 'E')
		cd->player_dir.x = 1;
	else if (c == 'W')
		cd->player_dir.x = -1;
}

void	fill_player(t_cub3d_data *cd)
{
	int	i;
	int	j;

	i = 0;
	while (cd->map[i])
	{
		j = 0;
		while (cd->map[i][j])
		{
			if (cd->map[i][j] == 'N' || cd->map[i][j] == 'S'
				|| cd->map[i][j] == 'E' || cd->map[i][j] == 'W')
			{
				cd->player_pos = (t_vector2){i + 0.5, j + 0.5};
				set_dir(cd, cd->map[i][j]);
				return ;
			}
			j++;
		}
		i++;
	}
}
