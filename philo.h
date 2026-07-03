/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42berlin.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:49 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 22:10:02 by abisiani         ###   ########.fr       */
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

typedef struct s_data	t_data;

typedef struct s_philo
{
	int					id;
	pthread_t			thread;
	int					left_fork;
	int					right_fork;
	int					meals_eaten;
	long				last_eaten;
	pthread_mutex_t		eating_mutex;
	t_data				*data;
}				t_philo;

typedef struct s_data
{
	pthread_mutex_t		*forks;
	t_philo				*philos;
	pthread_mutex_t		print_lock;
	int					stop_flag;
	pthread_mutex_t		stop_mutex;
	int					forks_mx_initialised;
	int					eating_mx_initialised;
	long				start_time;
	int					n_philos;
	long				time_to_eat;
	long				time_to_sleep;
	long				time_to_die;
	int					meals_to_eat;
}				t_data;

// Utils
int		ft_isdigit(int c);
long	get_time(void);
void	philo_sleep(t_data *data, long sleep_ms);
int		philo_atoi(const char *str);

void	print_phil(t_philo *p, char *txt);

// Init
int		init_forks_and_philos(t_data *data);
int		validate_input_and_init(char *argv[], t_data *data);

// Main philo behaviour
void	*philo(void *arg);

// Monitoring
void	set_stopped(t_data *data);
int		is_stopped(t_data *data);
void	monitor(t_data *data);

#endif
