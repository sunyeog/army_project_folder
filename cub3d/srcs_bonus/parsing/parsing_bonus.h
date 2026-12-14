/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 21:51:40 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_BONUS_H
# define PARSING_BONUS_H

# include "cub3d_defines_bonus.h"

int		cnt_ent(int fd);
int		parsing(char **av, t_cub3d_data *cd);

char	*skip(char *arr);
int		arr_len(char *line);
int		find_longest_len(char **arr, int index);
int		find_row_len(char **arr, int index);

int		cmp_idt(char **arr, char *idt);
int		check_idt(char **arr);
void	fill_texture(int tmp, char *ptr, t_cub3d_data *cd);
int		fill_null(char *ptr);
int		check_file(char **arr, t_cub3d_data *cd);

int		check_rgb(char **ptr);
int		fill_rgb(char **ptr, int tmp, t_cub3d_data *cd);

void	fill_map(char **map, char **arr, int index, int col);
char	**make_map(char **arr, int index);
void	set_dir(t_cub3d_data *cd, char c);
void	fill_player(t_cub3d_data *cd);

int		check_outline(t_cub3d_data *cd);
int		check_neighbor(t_cub3d_data *cd, int row, int col);
int		check_around(t_cub3d_data *cd);
int		test_valid_map(t_cub3d_data *cd);

int		check_valid(char **map, int *cnt);
int		valid_char(char **map);
int		situ_find_blank(char **map, int i);
int		if_blank_line(t_cub3d_data *cd);

#endif
