/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 00:07:50 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/18 23:20:45 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	exe_pthread(t_philo *philo, void *(*fp)(void *))
{
	int	i;

	i = 0;
	while (i < philo->data->nb_philo)
	{
		pthread_create(&philo[i].thread, NULL, fp, &philo[i]);
		i++;
	}
	monitoring(philo, philo->data);
	i = 0;
	while (i < philo->data->nb_philo)
	{
		pthread_join(philo[i].thread, NULL);
		i++;
	}
}

void	fork_destroy(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_destroy(&data->fork[i]);
		i++;
	}
}

void	mutex_destroy(t_philo *philo)
{
	int	i;

	i = 0;
	while (i < philo->data->nb_philo)
	{
		pthread_mutex_destroy(&philo[i].mutex);
		i++;
	}
	pthread_mutex_destroy(&philo->data->mutex_end);
	pthread_mutex_destroy(&philo->data->mutex_prt);
}

void	end_philo(t_philo *philo, t_data *data)
{
	fork_destroy(data);
	mutex_destroy(philo);
	free(philo);
	free(data->fork);
}

int	main(int ac, char **av)
{
	t_philo	*philo;
	t_data	data;
	void	*(*fp)(void *);

	if (parsing(ac, av, &data) == -1)
		return (0);
	fp = routine;
	if (set_fork(&data) == 0)
		return (0);
	philo = set_philo(&data);
	if (philo == NULL)
	{
		fork_destroy(&data);
		free(data.fork);
		return (0);
	}
	philo->data->start_time = get_ms();
	set_mutex(philo);
	exe_pthread(philo, fp);
	end_philo(philo, &data);
	return (0);
}
