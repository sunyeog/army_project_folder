/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 09:20:30 by ieonhan           #+#    #+#             */
/*   Updated: 2025/04/30 18:00:02 by jeonhan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_wordcnt(char const *s, char c)
{
	size_t	cnt;
	size_t	i;
	int		flag;

	if (!s)
		return (0);
	cnt = 0;
	i = 0;
	flag = 0;
	while (s[i])
	{
		if (s[i] == c)
			flag = 0;
		else if (flag == 0 && s[i] != c)
		{
			flag = 1;
			cnt++;
		}
		i++;
	}
	return (cnt);
}

static size_t	ft_wordlen(char const *s, char c)
{
	size_t	len;

	len = 0;
	while (*s && *s != c)
	{
		len++;
		s++;
	}
	return (len);
}

static void	*ft_strarrfree(char **strarr, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		free(strarr[i]);
		i++;
	}
	free(strarr);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	size_t	i;
	size_t	wordlen;

	if (!s)
		return (NULL);
	split = (char **)ft_calloc(sizeof(char *), ft_wordcnt(s, c) + 1);
	if (!split)
		return (NULL);
	i = 0;
	while (*s)
	{
		if (*s != c)
		{
			wordlen = ft_wordlen(s, c);
			split[i] = ft_substr(s, 0, wordlen);
			if (!split[i])
				return ((char **)ft_strarrfree(split, i));
			s += wordlen;
			i++;
		}
		else
			s++;
	}
	return (split);
}
