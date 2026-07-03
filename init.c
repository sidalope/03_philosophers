/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42berlin.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 00:55:23 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 22:10:04 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_forks(t_data *data)
{
	int		n_philos;

	n_philos = data->n_philos;
	data->forks = malloc(n_philos * sizeof(pthread_mutex_t));
	if (!data->forks)
	{
		printf("Malloc error\n");
		return (0);
	}
	while (data->eating_mx_initialised < n_philos)
	{
		if (pthread_mutex_init(&data->forks[data->forks_mx_initialised], NULL))
			return (0);
		data->forks_mx_initialised++;
		if (pthread_mutex_init(
				&data->philos[data->eating_mx_initialised].eating_mutex, NULL))
			return (0);
		data->eating_mx_initialised++;
	}
	return (1);
}

static int	init_philos(t_data *data)
{
	int		i;
	int		n_philos;

	i = 0;
	n_philos = data->n_philos;
	data->philos = malloc(n_philos * sizeof(t_philo));
	if (!data->philos)
	{
		printf("Malloc error\n");
		return (0);
	}
	memset(data->philos, 0, n_philos * sizeof(t_philo));
	while (i < n_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].data = data;
		data->philos[i].left_fork = i;
		data->philos[i].right_fork = (i + 1) % n_philos;
		i++;
	}
	return (1);
}

int	validate_input_and_init(char *argv[], t_data *data)
{
	int		i;

	i = 1;
	while (argv[i])
	{
		if (philo_atoi(argv[i]) < 1)
			return (0);
		i++;
	}
	data->n_philos = philo_atoi(argv[1]);
	data->time_to_die = philo_atoi(argv[2]);
	data->time_to_eat = philo_atoi(argv[3]);
	data->time_to_sleep = philo_atoi(argv[4]);
	data->meals_to_eat = -1;
	if (argv[5])
		data->meals_to_eat = philo_atoi(argv[5]);
	if (pthread_mutex_init(&data->print_lock, NULL))
		return (0);
	if (pthread_mutex_init(&data->stop_mutex, NULL))
	{
		pthread_mutex_destroy(&data->print_lock);
		return (0);
	}
	return (1);
}

int	init_forks_and_philos(t_data *data)
{
	if (!init_philos(data) || !init_forks(data))
		return (0);
	return (1);
}
