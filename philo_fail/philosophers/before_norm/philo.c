/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 00:08:27 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/19 10:16:45 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	situ_end(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->mutex_end);
	if (philo->data->if_end == 1 || philo->data->if_end == 2)
	{
		pthread_mutex_unlock(&philo->data->mutex_end);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->mutex_end);
	return (0);
}

void    start_eat(t_philo *philo)
{
	long long start;
	
	start = get_ms();
	pthread_mutex_lock(&philo->data->mutex_prt);
	if (situ_end(philo) == 1)
	{
		pthread_mutex_unlock(&philo->data->mutex_prt);
		return ;
	}
    printf("%lld %d is eating\n", get_ms() - philo->data->start_time,philo->id);
	pthread_mutex_unlock(&philo->data->mutex_prt);
	while (get_ms() - start < philo->data->time_eat)
		usleep(100);
}

int	start_sleep(t_philo *philo)
{
	long long start;

	start = get_ms();
	pthread_mutex_lock(&philo->data->mutex_prt);
	if (situ_end(philo) == 1)
	{
		pthread_mutex_unlock(&philo->data->mutex_prt);
		return (1);
	}
    printf("%lld %d is sleeping\n", get_ms() - philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->mutex_prt);
	while (get_ms() - start < philo->data->time_sleep)
		usleep(100);
	return (0);
}

void	start_think(t_philo *philo)
{
	long long	eat;
	long long	t;
	long long	res;
	long long	start;

	start = get_ms();
	pthread_mutex_lock(&philo->data->mutex_prt);
	if (situ_end(philo) == 1)
	{
		pthread_mutex_unlock(&philo->data->mutex_prt);
		return ;
	}
    printf("%lld %d is thinking\n", get_ms() - philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->mutex_prt);
	eat = philo->data->time_eat;
	t = philo->data->time_eat + philo->data->time_sleep;
	if (philo->data->nb_philo % 2 == 0)
		res = eat * 2 - t;
	else
		res = eat * 3 - t;
	if (res < 0)
		res = 0;
	while (get_ms() - start < res)
		usleep(100);
}

void	take_fork(pthread_mutex_t *fork, t_philo *philo)
{
	long long start;

	start = philo->data->start_time;
	pthread_mutex_lock(fork);
	pthread_mutex_lock(&philo->data->mutex_prt);
	if (situ_end(philo) == 1)
	{
		pthread_mutex_unlock(&philo->data->mutex_prt);
		return ;
	}
	printf("%lld %d has taken a fork\n", get_ms() - start, philo->id);
	pthread_mutex_unlock(&philo->data->mutex_prt);
}

void	take_forks(t_philo *philo, int	def_left)
{
	if (philo->id % 2 == 1)
	{
		take_fork(&philo->data->fork[def_left], philo);
		take_fork(&philo->data->fork[philo->id-1], philo);
	}
	else
	{
		take_fork(&philo->data->fork[philo->id-1], philo);
		take_fork(&philo->data->fork[def_left], philo);
	}
}


void	*routine(void *ptr)
{
	int	def_left;
	t_philo	*philo;

	philo = (t_philo *)ptr;
	if (philo->data->nb_philo == 1)
	{
		take_fork(&philo->data->fork[0], philo);
		while (situ_end(philo) == 0)
			usleep(100);
		pthread_mutex_unlock(&philo->data->fork[0]);
		return (0);
	}
	if (philo->id == 1)
		def_left = philo->data->nb_philo - 1;
	else
		def_left = philo->id - 2;
	while (situ_end(philo) != 1)
	{
		pthread_mutex_lock(&philo->data->mutex_end);
		if (philo->how_eat == philo->data->must_eat)
		{
			pthread_mutex_unlock(&philo->data->mutex_end);
			return (0);
		}
		pthread_mutex_unlock(&philo->data->mutex_end);
		take_forks(philo, def_left);
		pthread_mutex_lock(&philo->mutex);
		philo->last_meal = get_ms();
		pthread_mutex_unlock(&philo->mutex);
		start_eat(philo);
		pthread_mutex_lock(&philo->data->mutex_end);
		philo->how_eat++;
		pthread_mutex_unlock(&philo->data->mutex_end);
		pthread_mutex_unlock(&philo->data->fork[def_left]);
		pthread_mutex_unlock(&philo->data->fork[philo->id-1]);
		if (start_sleep(philo) == 1)
			return (0);
		start_think(philo);
	}
	return (0);
}