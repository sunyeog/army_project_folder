/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 23:20:32 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/26 06:32:16 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_cd(t_cub3d_data *cd)
{
	ft_bzero(cd, sizeof(t_cub3d_data));
	cd->texture_path_ea = NULL;
	cd->texture_path_no = NULL;
	cd->texture_path_so = NULL;
	cd->texture_path_we = NULL;
	cd->color_floor = -1;
	cd->color_ceiling = -1;
	cd->map = NULL;
	cd->arr = NULL;
	cd->map_size = (t_point2){0, 0};
	cd->player_pos = (t_vector2){0, 0};
	cd->player_dir = (t_vector2){0, 0};
	cd->last_time = get_time();
}

static void	destroy_cd(t_cub3d_data *cd)
{
	str_arr_free(cd->arr);
	str_arr_free(cd->map);
}

static void	tmp_cd(t_cub3d_data *cd)
{
	cd->texture_path_ea = "./textures/east.xpm";
	cd->texture_path_no = "./textures/north.xpm";
	cd->texture_path_so = "./textures/south.xpm";
	cd->texture_path_we = "./textures/west.xpm";
	cd->color_floor = (100 << 16) | (100 << 8) | 100;
	cd->color_ceiling = (200 << 16) | (200 << 8) | 200;
	cd->map = ft_split(" 111111111111, 000000000001, 001100011101,110000N000001,1001000010011,100001100000 ,111111111111 ", ',');
	cd->map_size = (t_point2){7, 13};
	cd->player_pos = (t_vector2){3.5, 6.5};
	cd->player_dir = (t_vector2){-1, 0};
	printf("------tmp data------\n");
	printf("path : %s\n%s\n%s\n%s\n", cd->texture_path_ea, cd->texture_path_no, cd->texture_path_so, cd->texture_path_we);
	printf("floor : 0x%06X\n", cd->color_floor);
	printf("ceiling : 0x%06X\n", cd->color_ceiling);
	printf("map_size : %d %d\n", cd->map_size.x, cd->map_size.y);
	printf("player_pos : %f %f\n", cd->player_pos.x, cd->player_pos.y);
	printf("player_dir : %f %f\n", cd->player_dir.x, cd->player_dir.y);
	for (int i = 0; i < cd->map_size.y; i++)
	{
		for (int j = 0; j < cd->map_size.x; j++)
		{
			printf("[%c]", cd->map[i][j]);
		}
		printf("\n");
	}
}

int	main(int argc, char **argv)
{
	t_cub3d_data	cd;

	init_cd(&cd);
	if (validate_arg(argc, argv) == FAIL)
		return (1);
	// if (parse(argv, &cd) == FAIL)
	// {
	// 	destroy(&cd);
	// 	return (1);
	// }
	tmp_cd(&cd); // 임시
	if (init_mlx_data(&cd) == FAIL)
	{
		destroy_mlx_data(&cd);
		destroy_cd(&cd);
		return (1);
	}
	draw(&cd);
	mlx_loop(cd.mlx_data.mlx);
	destroy_mlx_data(&cd);
	destroy_cd(&cd);
	return (0);
}
