/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 23:20:32 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/23 15:19:24 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mlx.h>
#include <libft.h>
#include <X11/X.h>
#include <X11/keysym.h>
#define WINDOW_Y 480
#define WINDOW_X 640

typedef struct s_sl_mlx
{
	void	*mlx;
	void	*window;
}	t_sl_mlx;

void	init_mlx_data(t_sl_mlx *mlx_data)
{
	mlx_data->mlx = mlx_init();
	mlx_data->window = mlx_new_window(
			mlx_data->mlx, WINDOW_X, WINDOW_Y, "jeonhan's cub3D_bonus");
}

void	destroy_mlx_data(t_sl_mlx *mlx_data)
{
	mlx_destroy_window(mlx_data->mlx, mlx_data->window);
	mlx_destroy_display(mlx_data->mlx);
	free(mlx_data->mlx);
}

void	hello_mlx(void)
{
	t_sl_mlx	mlx_data;

	init_mlx_data(&mlx_data);
	mlx_hook(
		mlx_data.window,
		DestroyNotify, NoEventMask,
		mlx_loop_end, mlx_data.mlx);
	mlx_string_put(
		mlx_data.mlx, mlx_data.window,
		0, WINDOW_Y / 2,
		0x00FFFFFF, "hello cub3D_bonus MLX!");
	mlx_loop(mlx_data.mlx);
	destroy_mlx_data(&mlx_data);
}

int	main(void)
{
	printf("hello cub3D_bonus!\n");
	ft_printf("hello cub3D_bonus! printed by ft_printf\n");
	printf("math pow(2,2) = %f\n", pow(2, 2));
	hello_mlx();
	return (0);
}
