/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:42:28 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	cnt_ent(int fd)
{
	int		i;
	int		r;
	int		cnt;
	char	buf[1024];

	cnt = 0;
	r = read(fd, buf, 1024);
	while (r > 0)
	{
		i = 0;
		while (i < r)
		{
			if (buf[i] == '\n')
				cnt++;
			i++;
		}
		r = read(fd, buf, 1024);
	}
	if (r < 0)
		return (-1);
	return (cnt);
}

int	count_len(char *path)
{
	int	fd;
	int	cnt;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (-1);
	cnt = cnt_ent(fd);
	close(fd);
	return (cnt);
}

int	read_file(char *path, int cnt, t_cub3d_data *cd)
{
	int		fd;
	int		i;
	char	**arr;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (1);
	arr = (char **)malloc(sizeof(char *) * (cnt + 2));
	if (arr == NULL)
	{
		close(fd);
		return (1);
	}
	cd->arr = arr;
	i = 0;
	while (i < cnt + 1)
	{
		arr[i] = get_next_line(fd);
		i++;
	}
	arr[i] = NULL;
	close(fd);
	return (0);
}

int	set_map(char **arr, int index, t_cub3d_data *cd)
{
	while ((arr[index] != NULL) && (skip(arr[index]) == NULL))
		index++;
	if (arr[index] == NULL)
		return (fail_with_error(FALSE, "Invalid_map"));
	cd->map = make_map(arr, index);
	if (cd->map == NULL)
		return (fail_with_error(TRUE, "malloc_error"));
	cd->map_size.y = find_row_len(arr, index);
	cd->map_size.x = find_longest_len(arr, index);
	if (test_valid_map(cd) == 1)
		return (fail_with_error(FALSE, "Invalid_map"));
	fill_player(cd);
	return (0);
}

int	parsing(char **av, t_cub3d_data *cd)
{
	int	cnt;
	int	index;

	cnt = count_len(av[1]);
	if (cnt == -1)
		return (fail_with_error(TRUE, av[1]));
	if (read_file(av[1], cnt, cd) == 1)
		return (fail_with_error(TRUE, av[1]));
	index = check_file(cd->arr, cd);
	if (index == -1)
		return (fail_with_error(FALSE, "Invalid_element"));
	if (set_map(cd->arr, index, cd) == 1)
		return (1);
	return (0);
}
