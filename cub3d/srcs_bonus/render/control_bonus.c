/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 02:22:53 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/30 16:09:00 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	rotate_player(t_cub3d_data *cd, double angle)
{
	double	old_x;
	double	old_y;

	old_x = cd->player_dir.x;
	old_y = cd->player_dir.y;
	cd->player_dir.x = old_x * cos(angle) - old_y * sin(angle);
	cd->player_dir.y = old_x * sin(angle) + old_y * cos(angle);
}

static t_bool	is_valid_point(t_cub3d_data *cd, double y, double x)
{
	if (y < 0 || y >= (double)cd->map_size.y)
		return (FALSE);
	if (x < 0 || x >= (double)cd->map_size.x)
		return (FALSE);
	if (cd->map[(int)y][(int)x] == '1' || cd->map[(int)y][(int)x] == ' ')
		return (FALSE);
	return (TRUE);
}

static t_bool	is_movable(t_cub3d_data *cd, double y, double x)
{
	if (!is_valid_point(cd, y - MARGIN, x - MARGIN))
		return (FALSE);
	if (!is_valid_point(cd, y - MARGIN, x + MARGIN))
		return (FALSE);
	if (!is_valid_point(cd, y + MARGIN, x - MARGIN))
		return (FALSE);
	if (!is_valid_point(cd, y + MARGIN, x + MARGIN))
		return (FALSE);
	return (TRUE);
}

static void	move_player(t_cub3d_data *cd, double dy, double dx)
{
	double		ny;
	double		nx;

	ny = cd->player_pos.y + dy;
	nx = cd->player_pos.x + dx;
	if (is_movable(cd, ny, cd->player_pos.x))
		cd->player_pos.y = ny;
	if (is_movable(cd, cd->player_pos.y, nx))
		cd->player_pos.x = nx;
}

int	update_loop(t_cub3d_data *cd)
{
	t_vector2	player_d;

	ft_bzero(&player_d, sizeof(t_vector2));
	if (!cd->keys.w && !cd->keys.s && !cd->keys.a
		&& !cd->keys.d && !cd->keys.left && !cd->keys.right)
		return (0);
	if (!is_frame_ready(cd->last_time))
		return (0);
	if (cd->keys.w)
		offset_vec2(&player_d, cd->player_dir.y, cd->player_dir.x);
	if (cd->keys.s)
		offset_vec2(&player_d, -cd->player_dir.y, -cd->player_dir.x);
	if (cd->keys.d)
		offset_vec2(&player_d, cd->player_dir.x, -cd->player_dir.y);
	if (cd->keys.a)
		offset_vec2(&player_d, -cd->player_dir.x, cd->player_dir.y);
	normalize_vec2(&player_d);
	move_player(cd, player_d.y * MOVE_SPEED, player_d.x * MOVE_SPEED);
	if (cd->keys.left)
		rotate_player(cd, -ROT_SPEED);
	if (cd->keys.right)
		rotate_player(cd, ROT_SPEED);
	draw(cd);
	return (0);
}
