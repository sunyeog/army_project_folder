/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy_mlx_data_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/22 10:14:41 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/17 22:45:05 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	destroy_img(void *mlx, t_img *img)
{
	if (img->img != NULL)
	{
		mlx_destroy_image(mlx, img->img);
		img->img = NULL;
		img->addr = NULL;
	}
}

void	destroy_mlx_data(t_cub3d_data *cd)
{
	t_mlx_data	*mlx;

	if (cd == NULL)
		return ;
	mlx = &cd->mlx_data;
	if (mlx->mlx == NULL)
		return ;
	destroy_img(mlx->mlx, &mlx->img_buffer);
	destroy_img(mlx->mlx, &mlx->img_wall_east);
	destroy_img(mlx->mlx, &mlx->img_wall_west);
	destroy_img(mlx->mlx, &mlx->img_wall_south);
	destroy_img(mlx->mlx, &mlx->img_wall_north);
	if (mlx->window != NULL)
	{
		mlx_destroy_window(mlx->mlx, mlx->window);
		mlx->window = NULL;
	}
	mlx_destroy_display(mlx->mlx);
	free(mlx->mlx);
	mlx->mlx = NULL;
}
