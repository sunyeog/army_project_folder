/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc_dda_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 01:03:10 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/23 14:21:58 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	is_outbounded(t_point2 *cell, t_point2 *map_size)
{
	return (cell->y < 0 || cell->x < 0
		|| cell->y >= map_size->y || cell->x >= map_size->x);
}

static void	init_dda(t_dda *dda, t_cub3d_data *cd, t_vector2 *v, t_wall *wall)
{
	ft_bzero(wall, sizeof(t_wall));
	ft_bzero(dda, sizeof(t_dda));
	if (v->y == 0)
		v->y = 1e-30;
	if (v->x == 0)
		v->x = 1e-30;
	if (v->y > 0)
		dda->step.y = 1;
	else
		dda->step.y = -1;
	if (v->x > 0)
		dda->step.x = 1;
	else
		dda->step.x = -1;
	dda->cell.y = floor(cd->player_pos.y);
	dda->cell.x = floor(cd->player_pos.x);
	dda->side_dist.y = (dda->cell.y + (v->y > 0) - cd->player_pos.y) / v->y;
	dda->side_dist.x = (dda->cell.x + (v->x > 0) - cd->player_pos.x) / v->x;
	dda->delta.y = fabs(1.0 / v->y);
	dda->delta.x = fabs(1.0 / v->x);
	dda->cur_pos.y = cd->player_pos.y;
	dda->cur_pos.x = cd->player_pos.x;
	dda->next.y = dda->side_dist.y;
	dda->next.x = dda->side_dist.x;
	dda->perp_d = 1e-4;
}

static void	step_to_x(t_cub3d_data *cd, t_vector2 *v, t_wall *wall, t_dda *dda)
{
	dda->cur_pos.y += v->y * dda->next.x;
	dda->cur_pos.x += v->x * dda->next.x;
	dda->cell.x += dda->step.x;
	dda->next.y -= dda->next.x;
	dda->perp_d += dda->next.x;
	dda->next.x = dda->delta.x;
	if (is_outbounded(&(dda->cell), &(cd->map_size)))
		return ;
	if (cd->map[dda->cell.y][dda->cell.x] == '1')
	{
		wall->hit_x = dda->cur_pos.y - dda->cell.y;
		wall->top = (WINDOW_Y - (int)(WINDOW_Y / dda->perp_d)) / 2;
		wall->bottom = (WINDOW_Y + (int)(WINDOW_Y / dda->perp_d)) / 2;
		if (dda->step.x > 0)
			wall->wall_texture = &(cd->mlx_data.img_wall_west);
		else
		{
			wall->hit_x = 1.0 - wall->hit_x;
			wall->wall_texture = &(cd->mlx_data.img_wall_east);
		}
		return ;
	}
}

static void	step_to_y(t_cub3d_data *cd, t_vector2 *v, t_wall *wall, t_dda *dda)
{
	dda->cur_pos.y += v->y * dda->next.y;
	dda->cur_pos.x += v->x * dda->next.y;
	dda->cell.y += dda->step.y;
	dda->next.x -= dda->next.y;
	dda->perp_d += dda->next.y;
	dda->next.y = dda->delta.y;
	if (is_outbounded(&(dda->cell), &(cd->map_size)))
		return ;
	if (cd->map[dda->cell.y][dda->cell.x] == '1')
	{
		wall->hit_x = dda->cur_pos.x - dda->cell.x;
		wall->top = (WINDOW_Y - (int)(WINDOW_Y / dda->perp_d)) / 2;
		wall->bottom = (WINDOW_Y + (int)(WINDOW_Y / dda->perp_d)) / 2;
		if (dda->step.y > 0)
		{
			wall->hit_x = 1.0 - wall->hit_x;
			wall->wall_texture = &(cd->mlx_data.img_wall_north);
		}
		else
			wall->wall_texture = &(cd->mlx_data.img_wall_south);
		return ;
	}
}

void	calc_dda(t_cub3d_data *cd, t_vector2 v, t_wall *wall)
{
	t_dda	dda;

	init_dda(&dda, cd, &v, wall);
	while (!is_outbounded(&(dda.cell), &(cd->map_size)))
	{
		if (dda.next.x < dda.next.y)
			step_to_x(cd, &v, wall, &dda);
		else
			step_to_y(cd, &v, wall, &dda);
		if (wall->wall_texture != NULL)
			return ;
	}
}
