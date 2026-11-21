/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 12:10:00 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/21 01:09:25 by sunhnoh          ###   ########.fr       */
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
		/* [추가] init 실패 검사 (전: pthread_mutex_init(&data->fork[i].mutex, NULL);) */
		if (pthread_mutex_init(&data->fork[i].mutex, NULL) != 0)
		{
			destroy_forks(data, i);	/* [추가] 0 ~ i-1번 포크만 destroy */
			free(data->fork);		/* [추가] 포크 배열 해제 */
			return (0);
		}
		i++;
	}
	return (1);
}

/* [변경] void -> int: 성공 1, 실패 0 */
int	set_mutex(t_philo *philo)
{
	int	i;

	i = 0;
	while (i < philo->data->nb_philo)
	{
		if (pthread_mutex_init(&philo[i].mutex, NULL) != 0)	/* [추가] */
			return (destroy_philo_mutex(philo, i), 0);		/* [추가] 0 ~ i-1번만 destroy 후 0 반환 */
		philo[i].last_meal = philo[i].data->start_time;
		i++;
	}
	if (pthread_mutex_init(&philo->data->mutex_end, NULL) != 0)	/* [추가] */
		return (destroy_philo_mutex(philo, i), 0);					/* [추가] 철학자 mutex 전부 destroy */
	if (pthread_mutex_init(&philo->data->mutex_prt, NULL) != 0)	/* [추가] */
	{
		pthread_mutex_destroy(&philo->data->mutex_end);				/* [추가] 이미 만든 mutex_end도 destroy */
		return (destroy_philo_mutex(philo, i), 0);
	}
	return (1);													/* [추가] 전부 성공 */
}

/* [추가] 앞에서부터 n개 포크 mutex만 destroy (fork_destroy는 전부 destroy) */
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

/* [추가] 앞에서부터 n명의 철학자 mutex만 destroy */
void	destroy_philo_mutex(t_philo *philo, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&philo[i].mutex);
		i++;
	}
}
