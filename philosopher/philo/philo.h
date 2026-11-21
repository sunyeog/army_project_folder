/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sunhnoh <sunhnoh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 00:08:14 by sunhnoh           #+#    #+#             */
/*   Updated: 2026/11/21 01:08:53 by sunhnoh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

# define INT_MAX 2147483647
# define INT_MIN -2147483648

typedef struct s_fork
{
	int				val;
	pthread_mutex_t	mutex;
}	t_fork;

typedef struct s_data
{
	int				nb_philo;
	long long		time_die;
	long long		time_eat;
	long long		time_sleep;
	int				must_eat;
	long long		start_time;
	int				if_end;
	t_fork			*fork;
	pthread_mutex_t	mutex_end;
	pthread_mutex_t	mutex_prt;
}	t_data;

typedef struct s_philo
{
	int				id;
	int				how_eat;
	long long		last_meal;
	t_data			*data;
	pthread_t		thread;
	pthread_mutex_t	mutex;
}	t_philo;

int			philo_atoi(char *str);
int			check_range(int ac, char **av, t_data *data);
int			check_num(int ac, char **av);
int			parsing(int ac, char **av, t_data *data);
long long	get_ms(void);
t_philo		*set_philo(t_data *data);
int			set_fork(t_data *data);
int			set_mutex(t_philo *philo);						/* [변경] void -> int */
void		destroy_forks(t_data *data, int n);				/* [추가] init.c */
void		destroy_philo_mutex(t_philo *philo, int n);		/* [추가] init.c */
int			all_full(t_philo *philo, t_data *data);
void		print_die(t_philo *philo, t_data *data, int i);
int			check_die(t_philo *philo, t_data *data, int i);
void		monitoring(t_philo *philo, t_data *data);
void		fail_create(t_philo *philo, int n);				/* [추가] monitor.c */
void		exe_pthread(t_philo *philo, void *(*fp)(void *));
void		fork_destroy(t_data *data);
void		mutex_destroy(t_philo *philo);
void		end_philo(t_philo *philo, t_data *data);
int			fail_init(t_data *data, t_philo *philo);		/* [추가] util.c */
int			situ_end(t_philo *philo);
void		start_eat(t_philo *philo);
int			start_sleep(t_philo *philo);
void		start_think(t_philo *philo);
int			try_fork(t_fork *fork);
void		put_fork(t_fork *fork);
int			take_fork(t_fork *fork, t_philo *philo);
int			take_forks(t_philo *philo, int def_left);
int			check_full(t_philo *philo);
void		eat_once(t_philo *philo, int def_left);
void		one_philo(t_philo *philo);
void		*routine(void *ptr);

#endif
