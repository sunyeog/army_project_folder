/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_vector_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:50:44 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/29 22:28:42 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

void	offset_vec2(t_vector2 *v, double dy, double dx)
{
	v->y += dy;
	v->x += dx;
}

void	normalize_vec2(t_vector2 *v)
{
	double		len;

	len = sqrt((v->y * v->y) + (v->x * v->x));
	if (len == 0)
		return ;
	v->y /= len;
	v->x /= len;
}
