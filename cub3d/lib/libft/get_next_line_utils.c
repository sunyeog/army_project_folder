/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 04:02:08 by jeonhan           #+#    #+#             */
/*   Updated: 2026/04/17 02:28:08 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*error_return(char **static_buf_addr, char **buf_addr)
{
	free(*static_buf_addr);
	*static_buf_addr = NULL;
	free(*buf_addr);
	return (NULL);
}

char	*find_line_split_pos(char *static_buf)
{
	size_t	i;

	if (static_buf == NULL)
		return (NULL);
	i = 0;
	while (static_buf[i] != '\0')
	{
		if (static_buf[i] == '\n')
			return (static_buf + i + 1);
		i++;
	}
	return (NULL);
}

char	*append_to_static_buf(\
	char **static_buf_addr, char **buf_addr, int read_count)
{
	char	*new_static_buf;
	size_t	static_buf_len;
	size_t	i;
	size_t	j;

	static_buf_len = 0;
	while (
		*static_buf_addr != NULL && (*static_buf_addr)[static_buf_len] != '\0')
		static_buf_len++;
	new_static_buf = malloc(static_buf_len + (size_t)read_count + 1);
	if (new_static_buf == NULL)
		return (NULL);
	i = -1;
	if (*static_buf_addr == NULL)
		i = 0;
	while (*static_buf_addr != NULL && (*static_buf_addr)[++i] != '\0')
		new_static_buf[i] = (*static_buf_addr)[i];
	j = -1;
	while (++j < (size_t)read_count)
		new_static_buf[i + j] = (*buf_addr)[j];
	new_static_buf[i + j] = '\0';
	free(*static_buf_addr);
	*static_buf_addr = new_static_buf;
	return (new_static_buf);
}

char	*split_line_from_static_buf(\
	char **static_buf_addr, char **buf_addr, char *split_pos)
{
	char	*ret;
	char	*new_static_buf;
	char	tmp;

	if (*static_buf_addr == NULL)
		return (error_return(static_buf_addr, buf_addr));
	if (split_pos == NULL)
	{
		ret = *static_buf_addr;
		*static_buf_addr = NULL;
	}
	else
	{
		tmp = split_pos[0];
		split_pos[0] = '\0';
		ret = gnl_strdup(*static_buf_addr);
		if (ret == NULL)
			return (error_return(static_buf_addr, buf_addr));
		split_pos[0] = tmp;
		new_static_buf = gnl_strdup(split_pos);
		free(*static_buf_addr);
		*static_buf_addr = new_static_buf;
	}
	free(*buf_addr);
	return (ret);
}

char	*gnl_strdup(const char *s)
{
	char	*dup;
	size_t	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	if (i == 0)
		return (NULL);
	dup = malloc(i + 1);
	if (dup == NULL)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}
