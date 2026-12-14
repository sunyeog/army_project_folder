/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 01:03:10 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/30 16:11:03 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	put_pixel(t_img *img, int y, int x, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

static int	get_texture_color(t_wall *wall, int y)
{
	int		tex_x;
	int		tex_y;
	t_img	*tex;

	tex = wall->wall_texture;
	if (wall->bottom <= wall->top)
		tex_y = 0;
	else
		tex_y = (int)((double)(y - wall->top) * tex->height
				/ (wall->bottom - wall->top));
	if (tex_y < 0)
		tex_y = 0;
	else if (tex_y >= tex->height)
		tex_y = wall->wall_texture->height - 1;
	tex_x = (int)(wall->hit_x * tex->width);
	if (tex_x < 0)
		tex_x = 0;
	else if (tex_x >= tex->width)
		tex_x = wall->wall_texture->width - 1;
	return (*(unsigned int *)(tex->addr
		+ (tex_y * tex->line_len + tex_x * (tex->bpp / 8))));
}

static void	get_wall_info(t_cub3d_data *cd, t_wall *wall, int x)
{
	t_vector2	ray;
	double		scaled_x;

	scaled_x = 2.0 * x / cd->mlx_data.img_buffer.width - 1.0;
	ray.y = cd->player_dir.y + (cd->player_dir.x * FOV_SCALE) * scaled_x;
	ray.x = cd->player_dir.x + (-cd->player_dir.y * FOV_SCALE) * scaled_x;
	calc_dda(cd, ray, wall);
}

static void	draw_columns(t_cub3d_data *cd)
{
	t_img		*img_buffer;
	int			y;
	int			x;
	t_wall		wall;

	img_buffer = &(cd->mlx_data.img_buffer);
	x = 0;
	while (x < img_buffer->width)
	{
		y = 0;
		get_wall_info(cd, &wall, x);
		while (y < img_buffer->height)
		{
			if (wall.wall_texture != NULL && y >= wall.top && y <= wall.bottom)
				put_pixel(img_buffer, y, x, get_texture_color(&wall, y));
			else if (y < img_buffer->height / 2)
				put_pixel(img_buffer, y, x, cd->color_ceiling);
			else
				put_pixel(img_buffer, y, x, cd->color_floor);
			y++;
		}
		x++;
	}
}

void	draw(t_cub3d_data *cd)
{
	draw_columns(cd);
	mlx_put_image_to_window(
		cd->mlx_data.mlx, cd->mlx_data.window,
		cd->mlx_data.img_buffer.img, 0, 0);
	cd->last_time = get_time();
}
