/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:10:00 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/19 12:10:00 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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
	pthread_mutex_t	*f;
	int				i;

	i = 0;
	f = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * data->nb_philo);
	if (f == NULL)
		return (0);
	data->fork = f;
	while (i < data->nb_philo)
	{
		pthread_mutex_init(&data->fork[i], NULL);
		i++;
	}
	return (1);
}

void	set_mutex(t_philo *philo)
{
	int	i;

	i = 0;
	while (i < philo->data->nb_philo)
	{
		pthread_mutex_init(&philo[i].mutex, NULL);
		philo[i].last_meal = philo[i].data->start_time;
		i++;
	}
	pthread_mutex_init(&philo->data->mutex_end, NULL);
	pthread_mutex_init(&philo->data->mutex_prt, NULL);
}
