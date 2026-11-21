/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:10:00 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/19 12:10:00 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	take_forks(t_philo *philo, int def_left)
{
	if (philo->id % 2 == 1)
	{
		take_fork(&philo->data->fork[def_left], philo);
		take_fork(&philo->data->fork[philo->id - 1], philo);
	}
	else
	{
		take_fork(&philo->data->fork[philo->id - 1], philo);
		take_fork(&philo->data->fork[def_left], philo);
	}
}

int	check_full(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->mutex_end);
	if (philo->how_eat == philo->data->must_eat)
	{
		pthread_mutex_unlock(&philo->data->mutex_end);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->mutex_end);
	return (0);
}

void	eat_once(t_philo *philo, int def_left)
{
	take_forks(philo, def_left);
	pthread_mutex_lock(&philo->mutex);
	philo->last_meal = get_ms();
	pthread_mutex_unlock(&philo->mutex);
	start_eat(philo);
	pthread_mutex_lock(&philo->data->mutex_end);
	philo->how_eat++;
	pthread_mutex_unlock(&philo->data->mutex_end);
	pthread_mutex_unlock(&philo->data->fork[def_left]);
	pthread_mutex_unlock(&philo->data->fork[philo->id - 1]);
}

void	one_philo(t_philo *philo)
{
	take_fork(&philo->data->fork[0], philo);
	while (situ_end(philo) == 0)
		usleep(100);
	pthread_mutex_unlock(&philo->data->fork[0]);
}

void	*routine(void *ptr)
{
	int		def_left;
	t_philo	*philo;

	philo = (t_philo *)ptr;
	if (philo->data->nb_philo == 1)
	{
		one_philo(philo);
		return (0);
	}
	if (philo->id == 1)
		def_left = philo->data->nb_philo - 1;
	else
		def_left = philo->id - 2;
	while (situ_end(philo) != 1)
	{
		if (check_full(philo) == 1)
			return (0);
		eat_once(philo, def_left);
		if (start_sleep(philo) == 1)
			return (0);
		start_think(philo);
	}
	return (0);
}
