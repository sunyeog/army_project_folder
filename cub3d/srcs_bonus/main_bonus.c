/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 23:20:32 by jeonhan           #+#    #+#             */
/*   Updated: 2026/12/01 11:54:07 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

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

int	main(int argc, char **argv)
{
	t_cub3d_data	cd;

	init_cd(&cd);
	if (validate_arg(argc, argv) == FAIL)
		return (1);
	if (parsing(argv, &cd) == FAIL)
	{
		destroy_cd(&cd);
		return (1);
	}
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
