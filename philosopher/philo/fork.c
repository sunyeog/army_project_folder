/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 20:30:00 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/21 02:32:25 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	try_fork(t_fork *fork)
{
	int	ret;

	ret = 0;
	pthread_mutex_lock(&fork->mutex);
	if (fork->val == 1)
	{
		fork->val = 0;
		ret = 1;
	}
	pthread_mutex_unlock(&fork->mutex);
	return (ret);
}

void	put_fork(t_fork *fork)
{
	pthread_mutex_lock(&fork->mutex);
	fork->val = 1;
	pthread_mutex_unlock(&fork->mutex);
}
