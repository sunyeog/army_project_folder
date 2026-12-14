/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_element_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:43:22 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	cmp_idt(char **arr, char *idt)
{
	int	i;

	i = 0;
	while (idt[i])
	{
		if (idt[i] != (*arr)[i])
			return (1);
		i++;
	}
	*arr += i;
	return (0);
}

int	check_idt(char **arr)
{
	if (cmp_idt(arr, "NO") == 0)
		return (0);
	if (cmp_idt(arr, "SO") == 0)
		return (1);
	if (cmp_idt(arr, "WE") == 0)
		return (2);
	if (cmp_idt(arr, "EA") == 0)
		return (3);
	if (cmp_idt(arr, "F") == 0)
		return (4);
	if (cmp_idt(arr, "C") == 0)
		return (5);
	return (-1);
}

void	fill_texture(int tmp, char *ptr, t_cub3d_data *cd)
{
	if (tmp == 0)
		cd->texture_path_no = ptr;
	else if (tmp == 1)
		cd->texture_path_so = ptr;
	else if (tmp == 2)
		cd->texture_path_we = ptr;
	else if (tmp == 3)
		cd->texture_path_ea = ptr;
}

int	check_line(char	*ptr, int *cnt, char idt[6], t_cub3d_data *cd)
{
	int	tmp;

	tmp = check_idt(&ptr);
	if (tmp == -1 || *ptr != ' ')
		return (-1);
	(*cnt)++;
	ptr = skip(ptr);
	if (ptr != NULL)
	{
		if (fill_null(ptr) == 1)
			return (-1);
		if (tmp >= 0 && tmp <= 3)
			fill_texture(tmp, ptr, cd);
		else if (fill_rgb(&ptr, tmp, cd) == 1)
			return (-1);
	}
	else
		return (-1);
	idt[tmp]++;
	if (idt[tmp] > 1)
		return (-1);
	else
		return (0);
}

int	check_file(char **arr, t_cub3d_data *cd)
{
	char	idt[6];
	char	*ptr;
	int		cnt;
	int		i;

	cnt = 0;
	i = 0;
	ft_memset(idt, 0, sizeof(idt));
	while (cnt < 6)
	{
		if (arr[i] == NULL)
			return (-1);
		ptr = skip(arr[i]);
		if (ptr != NULL)
		{
			if (check_line(ptr, &cnt, idt, cd) == -1)
				return (-1);
		}
		i++;
	}
	return (i);
}
