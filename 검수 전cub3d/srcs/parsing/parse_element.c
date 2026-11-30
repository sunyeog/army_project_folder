/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_element.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 21:28:54 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	cmp_idt(char **arr, char *idt)//식별자 구분 알고리즘 및 버퍼이동
{
	int	i;

	i = 0;
	while (idt[i])
	{
		if (idt[i] != (*arr)[i])
			return (1);
		i++;
	}
	*arr += i; //식별자 다음값 가리키기
	return (0);
}

int	check_idt(char **arr)//식별자 확인
{
	if (cmp_idt(arr, "NO") == 0)
		return (0);
	if (cmp_idt(arr, "SO") == 0)
		return (1);
	if (cmp_idt(arr, "WE") == 0)
		return (2);
	if (cmp_idt(arr, "EA") == 0)
		return (3);
	if (cmp_idt(arr, "F") == 0)
		return (4);
	if (cmp_idt(arr, "C") == 0)
		return (5);
	return (-1);
}

void	fill_texture(int tmp, char *ptr, t_cub3d_data *cd)
{
	if (tmp == 0)
		cd->texture_path_no = ptr;
	else if (tmp == 1)
		cd->texture_path_so = ptr;
	else if (tmp == 2)
		cd->texture_path_we = ptr;
	else if (tmp == 3)
		cd->texture_path_ea = ptr;
}

int	check_line(char	*ptr, int *cnt, char idt[6], t_cub3d_data *cd)
{
	int	tmp;

	tmp = check_idt(&ptr);//식별자확인 및 식별자 구별값 저장
	if (tmp == -1)
		return (-1); //식별자 이상 - 에러
	(*cnt)++;//식별자 발견->카운트
	ptr = skip(ptr);
	if (ptr != NULL) //요소 확인
	{
		if (fill_null(ptr) == 1) // 구조체의 요소들을 채우기 위한 arr재활용, 하는김에 요소가 여러개인 에러도 잡음
			return (-1);
		if (tmp >= 0 && tmp <= 3)
			fill_texture(tmp, ptr, cd);
		else if (fill_rgb(&ptr, tmp, cd) == 1) // rgb값에러
			return (-1);
	}
	else
		return (-1);// 식별자뒤에 요소가 없음
	idt[tmp]++;
	if (idt[tmp] > 1)
		return (-1); // 식별자 중복 발견
	else
		return (0);
}

int	check_file(char **arr, t_cub3d_data *cd)
{
	char	idt[6];
	char	*ptr;
	int		cnt;
	int		i;

	cnt = 0;
	i = 0;
	ft_memset(idt, 0, sizeof(idt));
	while (cnt < 6)
	{
		if (arr[i] == NULL)
			return (-1);// 식별자도 다 찾지못했는데 파일 끝에 도달했다? - 에러
		ptr = skip(arr[i]);
		if (ptr != NULL)//문자를 찾았으면
		{
			if (check_line(ptr, &cnt, idt, cd) == -1)
				return (-1);
		}
		i++;
	}
	return (i); //마지막 식별자 세로인덱스의 다음인덱스 반환
}
