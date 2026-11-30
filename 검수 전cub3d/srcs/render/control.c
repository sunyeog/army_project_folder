/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 02:22:53 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/23 17:51:06 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	rotate_player(t_cub3d_data *cd, double angle)
{
	double	old_x;
	double	old_y;

	old_x = cd->player_dir.x;
	old_y = cd->player_dir.y;
	cd->player_dir.x = old_x * cos(angle) - old_y * sin(angle);
	cd->player_dir.y = old_x * sin(angle) + old_y * cos(angle);
}

static void	move_player(t_cub3d_data *cd, double dy, double dx)
{
	double	nx;
	double	ny;

	ny = cd->player_pos.y + dy;
	nx = cd->player_pos.x + dx;
	if (ny >= 0 && ny < (double)cd->map_size.y
		&& cd->map[(int)ny][(int)cd->player_pos.x] != '1'
		&& cd->map[(int)ny][(int)cd->player_pos.x] != ' ')
		cd->player_pos.y = ny;
	if (nx >= 0 && nx < (double)cd->map_size.x
		&& cd->map[(int)cd->player_pos.y][(int)nx] != '1'
		&& cd->map[(int)cd->player_pos.y][(int)nx] != ' ')
		cd->player_pos.x = nx;
}

int	handle_key_press(int keycode, t_cub3d_data *cd)
{
	if (keycode == XK_Escape)
		mlx_loop_end(cd->mlx_data.mlx);
	else if (keycode == XK_w || keycode == XK_W)
		cd->keys.w = 1;
	else if (keycode == XK_s || keycode == XK_S)
		cd->keys.s = 1;
	else if (keycode == XK_a || keycode == XK_A)
		cd->keys.a = 1;
	else if (keycode == XK_d || keycode == XK_D)
		cd->keys.d = 1;
	else if (keycode == XK_Left)
		cd->keys.left = 1;
	else if (keycode == XK_Right)
		cd->keys.right = 1;
	return (0);
}

int	handle_key_release(int keycode, t_cub3d_data *cd)
{
	if (keycode == XK_w || keycode == XK_W)
		cd->keys.w = 0;
	else if (keycode == XK_s || keycode == XK_S)
		cd->keys.s = 0;
	else if (keycode == XK_a || keycode == XK_A)
		cd->keys.a = 0;
	else if (keycode == XK_d || keycode == XK_D)
		cd->keys.d = 0;
	else if (keycode == XK_Left)
		cd->keys.left = 0;
	else if (keycode == XK_Right)
		cd->keys.right = 0;
	return (0);
}

int	update_loop(t_cub3d_data *cd)
{
	if (!cd->keys.w && !cd->keys.s && !cd->keys.a
		&& !cd->keys.d && !cd->keys.left && !cd->keys.right)
		return (0);
	if (!is_frame_ready(cd->last_time))
		return (0);
	if (cd->keys.w)
		move_player(cd, cd->player_dir.y * MOVE_SPEED,
			cd->player_dir.x * MOVE_SPEED);
	if (cd->keys.s)
		move_player(cd, -cd->player_dir.y * MOVE_SPEED,
			-cd->player_dir.x * MOVE_SPEED);
	if (cd->keys.d)
		move_player(cd, cd->player_dir.x * MOVE_SPEED,
			-cd->player_dir.y * MOVE_SPEED);
	if (cd->keys.a)
		move_player(cd, -cd->player_dir.x * MOVE_SPEED,
			cd->player_dir.y * MOVE_SPEED);
	if (cd->keys.left)
		rotate_player(cd, -ROT_SPEED);
	if (cd->keys.right)
		rotate_player(cd, ROT_SPEED);
	draw(cd);
	return (0);
}
