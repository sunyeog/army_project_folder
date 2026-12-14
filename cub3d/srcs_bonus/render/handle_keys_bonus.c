/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_keys_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:07:31 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/30 16:07:41 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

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
