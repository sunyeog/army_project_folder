/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx_data_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 10:14:41 by jeonhan           #+#    #+#             */
/*   Updated: 2026/12/01 12:05:39 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static t_result	load_xpm_img(void *mlx, t_img *img, char *path)
{
	if (path == NULL)
	{
		print_error("Texture path is NULL");
		return (FAIL);
	}
	img->img = mlx_xpm_file_to_image(mlx, path, &img->width, &img->height);
	if (img->img == NULL)
	{
		print_error("Failed to load XPM texture");
		return (FAIL);
	}
	img->addr = mlx_get_data_addr(img->img, &img->bpp,
			&img->line_len, &img->endian);
	if (img->addr == NULL)
	{
		print_error("Failed to get texture data addr");
		return (FAIL);
	}
	return (SUCCESS);
}

static t_result	init_frame_buffer(t_cub3d_data *cd)
{
	t_img	*buf;

	buf = &cd->mlx_data.img_buffer;
	buf->width = WINDOW_X;
	buf->height = WINDOW_Y;
	buf->img = mlx_new_image(cd->mlx_data.mlx, WINDOW_X, WINDOW_Y);
	if (buf->img == NULL)
	{
		print_error("Failed to create frame buffer image");
		return (FAIL);
	}
	buf->addr = mlx_get_data_addr(buf->img, &buf->bpp,
			&buf->line_len, &buf->endian);
	if (buf->addr == NULL)
	{
		print_error("Failed to get buffer data addr");
		return (FAIL);
	}
	return (SUCCESS);
}

static t_result	init_mlx_image(t_cub3d_data *cd)
{
	if (init_frame_buffer(cd) == FAIL)
		return (FAIL);
	if (load_xpm_img(cd->mlx_data.mlx, &cd->mlx_data.img_wall_east,
			cd->texture_path_ea) == FAIL)
		return (FAIL);
	if (load_xpm_img(cd->mlx_data.mlx, &cd->mlx_data.img_wall_west,
			cd->texture_path_we) == FAIL)
		return (FAIL);
	if (load_xpm_img(cd->mlx_data.mlx, &cd->mlx_data.img_wall_south,
			cd->texture_path_so) == FAIL)
		return (FAIL);
	if (load_xpm_img(cd->mlx_data.mlx, &cd->mlx_data.img_wall_north,
			cd->texture_path_no) == FAIL)
		return (FAIL);
	return (SUCCESS);
}

t_result	init_mlx_data(t_cub3d_data *cd)
{
	cd->mlx_data.mlx = mlx_init();
	if (cd->mlx_data.mlx == NULL)
	{
		print_error("Failed to initialize MLX");
		return (FAIL);
	}
	if (init_mlx_image(cd) == FAIL)
		return (FAIL);
	cd->mlx_data.window = mlx_new_window(cd->mlx_data.mlx,
			WINDOW_X, WINDOW_Y, "cub3D");
	if (cd->mlx_data.window == NULL)
	{
		print_error("Failed to create MLX window");
		return (FAIL);
	}
	mlx_hook(cd->mlx_data.window, DestroyNotify, NoEventMask,
		mlx_loop_end, cd->mlx_data.mlx);
	mlx_hook(cd->mlx_data.window, KeyPress, KeyPressMask,
		handle_key_press, cd);
	mlx_hook(cd->mlx_data.window, KeyRelease, KeyReleaseMask,
		handle_key_release, cd);
	mlx_loop_hook(cd->mlx_data.mlx, update_loop, cd);
	return (SUCCESS);
}
