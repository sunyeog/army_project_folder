/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:10:00 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/19 12:10:00 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_full(t_philo *philo, t_data *data)
{
	int	i;

	i = 0;
	while (i < philo->data->nb_philo)
	{
		pthread_mutex_lock(&data->mutex_end);
		if (philo[i].how_eat != philo->data->must_eat)
		{
			pthread_mutex_unlock(&data->mutex_end);
			break ;
		}
		pthread_mutex_unlock(&data->mutex_end);
		i++;
	}
	if (i == data->nb_philo)
	{
		pthread_mutex_lock(&data->mutex_end);
		data->if_end = 2;
		pthread_mutex_unlock(&data->mutex_end);
		return (1);
	}
	return (0);
}

void	print_die(t_philo *philo, t_data *data, int i)
{
	pthread_mutex_lock(&data->mutex_end);
	data->if_end = 1;
	pthread_mutex_unlock(&data->mutex_end);
	pthread_mutex_unlock(&philo[i].mutex);
	printf("%lld %d died\n", get_ms() - data->start_time, i + 1);
	pthread_mutex_unlock(&philo->data->mutex_prt);
}

int	check_die(t_philo *philo, t_data *data, int i)
{
	int	flag;

	flag = 0;
	pthread_mutex_lock(&philo[i].mutex);
	pthread_mutex_lock(&philo->data->mutex_prt);
	pthread_mutex_lock(&data->mutex_end);
	if (philo[i].how_eat != philo->data->must_eat)
	{
		pthread_mutex_unlock(&data->mutex_end);
		flag = 1;
		if (get_ms() - philo[i].last_meal > data->time_die)
		{
			print_die(philo, data, i);
			return (1);
		}
	}
	if (flag == 0)
		pthread_mutex_unlock(&data->mutex_end);
	pthread_mutex_unlock(&philo[i].mutex);
	pthread_mutex_unlock(&philo->data->mutex_prt);
	return (0);
}

void	monitoring(t_philo *philo, t_data *data)
{
	int	i;

	while (1)
	{
		if (all_full(philo, data) == 1)
			return ;
		i = 0;
		while (i < philo->data->nb_philo)
		{
			if (check_die(philo, data, i) == 1)
				return ;
			i++;
			usleep(5);
		}
	}
}

/*
** [추가] create가 n번째에서 실패했을 때
** 1) if_end = 1로 이미 만든 철학자들에게 "끝"을 알림
** 2) 실제로 만든 0 ~ n-1번만 join (만들지 않은 스레드는 join하지 않음)
*/
void	fail_create(t_philo *philo, int n)
{
	int	i;

	pthread_mutex_lock(&philo->data->mutex_end);
	philo->data->if_end = 1;
	pthread_mutex_unlock(&philo->data->mutex_end);
	i = 0;
	while (i < n)
	{
		pthread_join(philo[i].thread, NULL);
		i++;
	}
}
