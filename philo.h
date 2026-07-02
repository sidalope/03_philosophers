/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:49 by abisani           #+#    #+#             */
/*   Updated: 2026/07/02 19:53:33 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <pthread.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>

typedef struct s_data t_data;

typedef struct s_philo
{
	int			id;
	pthread_t	thread;
	int			left_fork;
	int			right_fork;
	t_data		*data;
}				t_philo;

typedef struct s_data
{
	pthread_mutex_t		*forks;
	t_philo				*philos;
	pthread_mutex_t		print_lock;
	int					forks_initialised;
	long				start_time;
	int					n_philos;
	long				time_to_eat;
	long				time_to_sleep;
	long				time_to_die;
}				t_data;

// Utils
int		ft_atoi(const char *str);
long	get_time(void);

void	print_phil(t_philo *p, char *txt);

// Init
int		init_forks_and_philos(t_data *data);

// Main philo behaviour
void	*philo(void *arg);

#endif
