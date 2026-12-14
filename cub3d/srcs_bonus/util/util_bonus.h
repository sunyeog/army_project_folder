/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_bonus.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 14:38:38 by jeonhan           #+#    #+#             */
/*   Updated: 2026/11/29 22:29:03 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_BONUS_H
# define UTIL_BONUS_H

# include "cub3d_defines_bonus.h"

//handle_error.c
void		print_error(const char *err_msg);
void		print_system_error(const char *err_msg);
t_result	fail_with_error(t_bool is_sys_error, char *err_msg);

//free_resource.c
void		str_arr_free(char **str_arr);

//handle_time.c
long long	get_time(void);
t_bool		is_frame_ready(long long last_time);

//handle_vector.c
void		offset_vec2(t_vector2 *v, double dy, double dx);
void		normalize_vec2(t_vector2 *v);

#endif
