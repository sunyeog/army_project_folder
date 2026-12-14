/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_util_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/30 18:44:01 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

char	*skip(char *arr)
{
	int	i;

	i = 0;
	while (arr[i] != '\0' && arr[i] != '\n')
	{
		if (arr[i] != ' ')
			return (&arr[i]);
		i++;
	}
	return (NULL);
}

int	arr_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	return (i);
}

int	find_longest_len(char **arr, int index)
{
	int	longest;

	longest = arr_len(arr[index]);
	while (arr[index] != NULL)
	{
		if (longest < arr_len(arr[index]))
			longest = arr_len(arr[index]);
		index++;
	}
	return (longest);
}

int	find_row_len(char **arr, int index)
{
	int	len;

	len = 0;
	while (arr[index] != NULL)
	{
		len++;
		index++;
	}
	return (len);
}
