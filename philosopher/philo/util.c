/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 14:00:56 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/08/30 16:54:27 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	philo_atoi(char *str)
{
	long long int	result;

	result = 0;
	while (*str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - '0');
		if (result > INT_MAX)
			return (-1);
		str++;
	}
	return (result);
}

/*
** [추가] 초기화 실패 시 정리 (set_philo 실패, set_mutex 실패 공용)
** free(NULL)은 아무 일도 안 해서 philo가 NULL이어도 안전
*/
int	fail_init(t_data *data, t_philo *philo)
{
	fork_destroy(data);
	free(philo);
	free(data->fork);
	return (0);
}
