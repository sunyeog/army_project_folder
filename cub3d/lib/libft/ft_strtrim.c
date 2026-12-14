/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 03:45:38 by jeonhan           #+#    #+#             */
/*   Updated: 2025/04/30 17:21:01 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	left;
	size_t	right;

	if (!s1 || !set)
		return (NULL);
	right = ft_strlen(s1);
	if (right == 0)
		return (ft_strdup(""));
	right -= 1;
	left = 0;
	while (s1[left] && ft_strchr(set, s1[left]))
		left++;
	while (right > left && s1[right] && ft_strchr(set, s1[right]))
		right--;
	return (ft_substr(s1, left, right - left + 1));
}
