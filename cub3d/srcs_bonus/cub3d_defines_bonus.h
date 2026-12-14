/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_defines_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 12:15:18 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/30 19:59:28 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_DEFINES_BONUS_H
# define CUB3D_DEFINES_BONUS_H

# include "libft.h"

# define WINDOW_Y 480
# define WINDOW_X 640
# define FOV_SCALE	0.66
# define MOVE_SPEED	0.01
# define ROT_SPEED	0.01
# define FRAME_MS 5
# define MARGIN 0.1

typedef enum e_result
{
	SUCCESS = 0,
	FAIL
}	t_result;

typedef enum e_bool
{
	FALSE = 0,
	TRUE
}	t_bool;

typedef struct s_point2
{
	int	y;
	int	x;
}	t_point2;

typedef struct s_vector2
{
	double	y;
	double	x;
}	t_vector2;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_mlx_data
{
	void	*mlx;
	void	*window;
	t_img	img_buffer;
	t_img	img_wall_east;
	t_img	img_wall_west;
	t_img	img_wall_south;
	t_img	img_wall_north;
}	t_mlx_data;

typedef struct s_keys
{
	int	w;
	int	s;
	int	a;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_cub3d_data
{
	char		*texture_path_ea;
	char		*texture_path_we;
	char		*texture_path_so;
	char		*texture_path_no;
	int			color_floor;
	int			color_ceiling;
	char		**arr;
	char		**map;
	t_point2	map_size;
	t_vector2	player_pos;
	t_vector2	player_dir;
	t_keys		keys;
	t_mlx_data	mlx_data;
	long long	last_time;
}	t_cub3d_data;

typedef union u_color
{
	int				i;
	unsigned char	c[4];
}	t_color;

#endif