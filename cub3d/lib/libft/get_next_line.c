/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 04:02:07 by jeonhan           #+#    #+#             */
/*   Updated: 2026/04/17 02:28:27 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*get_next_line(int fd)
{
	static char	*static_buf[FD_LIMIT];
	char		*buf;
	char		*split_pos;
	int			read_count;

	buf = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (error_return(&static_buf[fd], &buf));
	buf = malloc(BUFFER_SIZE);
	if (buf == NULL)
		return (error_return(&static_buf[fd], &buf));
	split_pos = find_line_split_pos(static_buf[fd]);
	while (split_pos == NULL)
	{
		read_count = read(fd, buf, BUFFER_SIZE);
		if (read_count == 0)
			break ;
		if (read_count < 0 || append_to_static_buf(
				&static_buf[fd], &buf, read_count) == NULL)
			return (error_return(&static_buf[fd], &buf));
		split_pos = find_line_split_pos(static_buf[fd]);
	}
	return (split_line_from_static_buf(&static_buf[fd], &buf, split_pos));
}
