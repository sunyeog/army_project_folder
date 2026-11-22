/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:10:00 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/23 05:49:57 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_forks(t_data *data, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&data->fork[i].mutex);
		i++;
	}
}

void	destroy_all_mutex(t_philo *philo, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&philo[i].mutex);
		i++;
	}
}

t_philo	*set_philo(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = 0;
	philo = (t_philo *)malloc(sizeof(t_philo) * data->nb_philo);
	if (philo == NULL)
		return (NULL);
	while (i < data->nb_philo)
	{
		philo[i].id = i + 1;
		philo[i].data = data;
		philo[i].how_eat = 0;
		i++;
	}
	return (philo);
}

int	set_fork(t_data *data)
{
	t_fork	*f;
	int		i;

	i = 0;
	f = (t_fork *)malloc(sizeof(t_fork) * data->nb_philo);
	if (f == NULL)
		return (0);
	data->fork = f;
	while (i < data->nb_philo)
	{
		data->fork[i].val = 1;
		if (pthread_mutex_init(&data->fork[i].mutex, NULL) != 0)
		{
			destroy_forks(data, i);
			free(data->fork);
			return (0);
		}
		i++;
	}
	return (1);
}

int	set_mutex(t_philo *philo)
{
	int	i;

	i = 0;
	while (i < philo->data->nb_philo)
	{
		if (pthread_mutex_init(&philo[i].mutex, NULL) != 0)
			return (destroy_all_mutex(philo, i), 0);
		philo[i].last_meal = philo[i].data->start_time;
		i++;
	}
	if (pthread_mutex_init(&philo->data->mutex_end, NULL) != 0)
		return (destroy_all_mutex(philo, i), 0);
	if (pthread_mutex_init(&philo->data->mutex_prt, NULL) != 0)
	{
		pthread_mutex_destroy(&philo->data->mutex_end);
		return (destroy_all_mutex(philo, i), 0);
	}
	return (1);
}
