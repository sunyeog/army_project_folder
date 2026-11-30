/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_util.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 20:30:00 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	*skip(char *arr)
{
	int	i;

	i = 0;
	while (arr[i] != '\0' && arr[i] != '\n')// 한 줄의 끝일때까지
	{
		if (arr[i] != ' ')
			return (&arr[i]);
		i++;
	}
	return (NULL);//스페이스밖에 없다, 즉 내용이 없다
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
