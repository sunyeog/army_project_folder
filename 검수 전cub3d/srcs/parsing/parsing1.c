/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 20:30:00 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

int	parsing(char **av, t_cub3d_data *cd)
{
	int		fd;
	int		cnt;
	int		i;
	int		index;
	char	**arr;

	fd = open(av[1], O_RDONLY);
	if (fd == -1)
		return (1);
	cnt = cnt_ent(fd);
	if (cnt == -1)
	{
		close(fd);
		return (1);
	}
	close(fd);
	fd = open(av[1], O_RDONLY);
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
	index = check_file(arr, cd);
	if (index == -1)
		return (1);
	while ((arr[index] != NULL) && (skip(arr[index]) == NULL)) //요소는 다 있는데 맵이 없을경우
		index++;
	if (arr[index] == NULL)
		return (1);
	cd->map = make_map(arr, index);
	if (cd->map == NULL)
		return (1);
	cd->map_size.y = find_row_len(arr, index);
	cd->map_size.x = find_longest_len(arr, index);
	if (test_valid_map(cd) == 1) //맵 테스트 에러
		return (1);
	fill_player(cd);
	return (0);
}
