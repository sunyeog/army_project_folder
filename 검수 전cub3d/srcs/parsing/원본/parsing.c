/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 16:53:35 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/29 20:05:35 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./../cub3d.h"

int cnt_ent(int fd)
{
    int i;
    int r;
    int cnt;
    char buf[1024];

    cnt = 0;
    while ((r = read(fd, buf, 1024)) > 0)
    {
		i = 0;
		while (i < r)
		{
			if (buf[i] == '\n')
				cnt++;
			i++;
		}
	}
	if (r < 0)
		return (-1);
	return (cnt);
}

char *skip(char *arr)
{
	int	i;

	i = 0;
	while (arr[i] != '\0' && arr[i] != '\n')// 한 줄의 끝일때까지
	{
		if (arr[i] != ' ')
			return (&arr[i]);
		i++;
	}
	return (NULL);//스페이스밖에 없다, 즉 내용이 없다
}

//-----------------------------------------------------------------------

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
	if(cmp_idt(arr, "NO") == 0)
		return (0);
	if(cmp_idt(arr, "SO") == 0)
		return (1);
	if(cmp_idt(arr, "WE") == 0)
		return (2);
	if(cmp_idt(arr, "EA") == 0)
		return (3);
	if(cmp_idt(arr, "F") == 0)
		return (4);
	if(cmp_idt(arr, "C") == 0)
		return (5);
	return (-1);
}

//-----------------------------------------------------------------------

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

//-----------------------------------------------------------------------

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
	t_color color;
	int		i;
	int		res[3];

	i = 0;
	while (i < 3)
	{
		if ((res[2 - i] = check_rgb(ptr)) == -1) // 값 거꾸로 저장->BGR순서 / 255초과 및 숫자없음검사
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

//-----------------------------------------------------------------------

int	check_file(char **arr, t_cub3d_data *cd)
{
	char idt[6];
	char *ptr;
	int	cnt;
	int	tmp;
	int	i;

	cnt = 0;
	i = 0;
	ft_memset(idt, 0, sizeof(idt));
	while (cnt < 6)
	{
		if (arr[i] == NULL)
			return (-1);// 식별자도 다 찾지못했는데 파일 끝에 도달했다? - 에러
		if ((ptr = skip(arr[i])) != NULL)//문자를 찾았으면
		{
			if ((tmp = check_idt(&ptr)) == -1)//식별자확인 및 식별자 구별값 저장
				return (-1); //식별자 이상 - 에러
			cnt++;//식별자 발견->카운트
			if ((ptr = skip(ptr)) != NULL) //요소 확인
			{
				if(fill_null(ptr) == 1) // 구조체의 요소들을 채우기 위한 arr재활용, 하는김에 요소가 여러개인 에러도 잡음
					return (-1);
				if (tmp >= 0 && tmp <= 3) 
					fill_texture(tmp, ptr, cd);
				else
				{
					if (fill_rgb(&ptr, tmp, cd) == 1) // rgb값에러
						return (-1);
				}
			}
			else
				return (-1);// 식별자뒤에 요소가 없음
			idt[tmp]++;
			if(idt[tmp] > 1)
				return (-1); // 식별자 중복 발견
		}
		i++;
	}
	return (i); //마지막 식별자 세로인덱스의 다음인덱스 반환
}

//-----------------------------------------------------------------------

int	arr_len(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	return (i);
}

int	find_longest_len(char **arr, int index)
{
	int	longest;

	longest = arr_len(arr[index]);
	while (arr[index] != NULL)
	{
		if (longest < arr_len(arr[index]))
			longest = arr_len(arr[index]);
		index++;
	}
	return (longest);
}

int	find_row_len(char **arr, int index)
{
	int	len;

	len = 0;
	while (arr[index] != NULL)
	{
		len++;
		index++;
	}
	return (len);
}

void	fill_map(char **map, char **arr, int index, int col)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (arr[index][j] && arr[index][j] != '\n')
		{
			map[i][j] = arr[index][j];
			j++;
		}
		while (j < col)
		{
			map[i][j] = ' ';
			j++;
		}
		index++;
		i++;
	}
}

char **make_map(char **arr, int index)
{
	int		row;
	int		col;
	int		i;
	char	**map;
	char	*line;

	i = 0;
	row = find_row_len(arr, index);
	col = find_longest_len(arr, index);
	map = (char **)malloc(sizeof(char *) * (row + 1));
	if (map == NULL)
		return (NULL);
	while (i < row)
	{
		line = (char *)malloc(sizeof(char) * (col + 1));
		map[i] = line;
		if (line == NULL)
		{
			str_arr_free(map);
			return (NULL);
		}
		line[col] = '\0';
		i++;
	}
	map[i] = NULL;
	fill_map(map, arr, index, col);
	return (map);
}

//----------------------------------------------------------------------맵유효성검사 시작

int	valid_char(char **map)
{
	int	i;
	int	j;
	int	cnt;

	i = 0;
	cnt = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' && map[i][j] != 'N' && map[i][j] != 'S'
				&& map[i][j] != 'E' && map[i][j] != 'W' && map[i][j] != ' ')//비허용문자 들어왔을경우
				return (1);
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')//플레이어 카운트
				cnt++;
			if (cnt > 1) //플레이어가 한명이 아닐경우 에러
				return (1);
			j++;
		}
		i++;
	}
	if (cnt == 0)
		return (1);//플레이어 없음
	return (0);
}

int	check_outline(t_cub3d_data *cd)
{
	int	i;

	i = 0;
	while (cd->map[0][i] && cd->map[cd->map_size.y - 1][i])
	{
		if (cd->map[0][i] != '1' && cd->map[0][i] != ' ')
			return (1);
		if (cd->map[cd->map_size.y - 1][i] != '1'
			&& cd->map[cd->map_size.y - 1][i] != ' ')
			return (1);
		i++;
	}
	i = 0;
	while (cd->map[i])
	{
		if (cd->map[i][0] != '1' && cd->map[i][0] != ' ')
			return (1);
		if (cd->map[i][cd->map_size.x - 1] != '1'
			&& cd->map[i][cd->map_size.x - 1] != ' ')
			return (1);
		i++;
	}
	return (0);
}

int	check_neighbor(t_cub3d_data *cd, int row, int col)
{
	if (row < 0 || row >= cd->map_size.y)
		return (0);
	if (col < 0 || col >= cd->map_size.x)
		return (0);
	if (cd->map[row][col] != '1' && cd->map[row][col] != ' ')
		return (1);
	return (0);
}

int	check_around(t_cub3d_data *cd)
{
	int	i;
	int	j;

	i = 0;
	while (cd->map[i])
	{
		j = 0;
		while (cd->map[i][j])
		{
			if (cd->map[i][j] == ' ')
			{
				if (check_neighbor(cd, i - 1, j) == 1)
					return (1);
				if (check_neighbor(cd, i + 1, j) == 1)
					return (1);
				if (check_neighbor(cd, i, j - 1) == 1)
					return (1);
				if (check_neighbor(cd, i, j + 1) == 1)
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	situ_find_blank(char **map, int	i)
{
	while (map[i])
	{
		if (skip(map[i]) != NULL) // 줄이 안비어있으면
			return (1);
		i++;
	}
	return (0);
}

int	if_blank_line(t_cub3d_data *cd)
{
	int	i;

	i = 0;
	while (cd->map[i])
	{
		if (skip(cd->map[i]) == NULL)
		{
			if (situ_find_blank(cd->map, i) == 1)
				return (1);
			else
				return (0);
		}
		i++;
	}
	return (0);
}

int	test_vaild_map(t_cub3d_data *cd)
{
	if (valid_char(cd->map) == 1) //0, 1, N, S, E, W, 공백 외에 다른문자가 있을경우
		return (1);
	if (check_outline(cd) == 1) // 맵 테두리에 벽이랑 공백외에 문자가 있을경우
		return (1);
	if (check_around(cd) == 1)//한 위치의 상하좌우검사를통해 맵 규칙에 위배될경우
		return (1);
	if (if_blank_line(cd) == 1)//빈줄이 있을경우 밑에 맵이 더 있냐 없냐 판단
		return (1);
	return (0);
}

//----------------------------------------------------------------------값 넣기 시작

void	set_dir(t_cub3d_data *cd, char c)
{
	cd->player_dir = (t_vector2){0, 0};
	if (c == 'N')
		cd->player_dir.y = -1;
	else if (c == 'S')
		cd->player_dir.y = 1;
	else if (c == 'E')
		cd->player_dir.x = 1;
	else if (c == 'W')
		cd->player_dir.x = -1;
}

void	fill_player(t_cub3d_data *cd)
{
	int	i;
	int	j;

	i = 0;
	while (cd->map[i])
	{
		j = 0;
		while (cd->map[i][j])
		{
			if (cd->map[i][j] == 'N' || cd->map[i][j] == 'S'
				|| cd->map[i][j] == 'E' || cd->map[i][j] == 'W')
			{
				cd->player_pos = (t_vector2){i + 0.5, j + 0.5};
				set_dir(cd, cd->map[i][j]);
				return ;
			}
			j++;
		}
		i++;
	}
}

int parsing(char **av, t_cub3d_data *cd)
{
	int fd;
    int cnt;
	int	i;
	int	index;
	char **arr;
	
	fd = open(av[1], O_RDONLY);
	if (fd == -1)
		return (1);
	cnt = cnt_ent(fd);
	if (cnt == -1)
	{
		close (fd);
		return (1);
	}
    close (fd);

	fd = open(av[1], O_RDONLY);
	if (fd == -1)
		return (1);
	arr = (char **)malloc(sizeof(char *) * (cnt + 2));
	if (arr == NULL)
	{
		close (fd);
		return (1);
	}
	cd->arr = arr;
	
	i = 0;
	while (i < cnt + 1)
	{
		arr[i] = get_next_line(fd);
		i++;
	}
	arr[i] = NULL;
	close (fd);

	if ((index = check_file(arr, cd)) == -1)
		return (1);
	while ((arr[index] != NULL) && (skip(arr[index]) == NULL)) //요소는 다 있는데 맵이 없을경우
		index++;
	if (arr[index] == NULL)
		return (1);
	if((cd->map = make_map(arr, index)) == NULL)
		return (1);
	cd->map_size.y = find_row_len(arr, index);
	cd->map_size.x = find_longest_len(arr, index);
	if (test_valid_map(cd) == 1) //맵 테스트 에러
		return (1);
	fill_player(cd);
	//진행중
	return (0);
}