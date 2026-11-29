/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rgb.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 21:15:12 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	fill_null(char *ptr)
{
	int	i;

	i = 0;
	while (ptr[i] && ptr[i] != '\n' && ptr[i] != ' ')
		i++;
	if (skip(&ptr[i]) != NULL) //요소 뒤에 문자가 더 있을경우 에러
		return (1);
	if (ptr[i] == '\n' || ptr[i] == ' ')
		ptr[i] = '\0';
	return (0);
}

int	check_rgb(char **ptr) // 한글자씩 정수변환하며 숫자가 있는지, 255초과하진 않는지 확인
{
	int	res;
	int	cnt;

	cnt = 0;
	res = 0;
	while (**ptr >= '0' && **ptr <= '9')
	{
		res = res * 10 + (**ptr - '0');
		if (res > 255)
			return (-1);
		(*ptr)++;
		cnt++;
	}
	if (cnt == 0)
		return (-1);
	return (res);
}

int	fill_rgb(char **ptr, int tmp, t_cub3d_data *cd)
{
	t_color	color;
	int		i;
	int		res[3];

	i = 0;
	while (i < 3)
	{
		res[2 - i] = check_rgb(ptr); // 값 거꾸로 저장->BGR순서 / 255초과 및 숫자없음검사
		if (res[2 - i] == -1)
			return (1); // -에러
		if ((2 - i != 0 && **ptr != ',') || (2 - i == 0 && **ptr != '\0'))// ','2개와'\0'1개인 형태 확인
			return (1);
		if (2 - i != 0)
			(*ptr)++;
		i++;
	}
	color.i = 0;
	color.c[0] = res[0];
	color.c[1] = res[1];
	color.c[2] = res[2]; //16진수변환 완료
	if (tmp == 4)
		cd->color_floor = color.i;
	if (tmp == 5)
		cd->color_ceiling = color.i;
	return (0);
}
