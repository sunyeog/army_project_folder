/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 14:38:38 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/23 13:20:55 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_BONUS_H
# define RENDER_BONUS_H

# include "cub3d_defines_bonus.h"

typedef struct s_wall
{
	int		top;
	int		bottom;
	t_img	*wall_texture;
	double	hit_x;
}	t_wall;

typedef struct s_dda
{
	t_point2	step;
	t_point2	cell;
	t_vector2	side_dist;
	t_vector2	delta;
	t_vector2	cur_pos;
	t_vector2	next;
	double		perp_d;
}	t_dda;

t_result	init_mlx_data(t_cub3d_data *cd);
void		destroy_mlx_data(t_cub3d_data *cd);
void		draw(t_cub3d_data *cd);
void		calc_dda(t_cub3d_data *cd, t_vector2 v, t_wall *wall);
int			handle_key_press(int keycode, t_cub3d_data *cd);
int			handle_key_release(int keycode, t_cub3d_data *cd);
int			update_loop(t_cub3d_data *cd);

#endif
