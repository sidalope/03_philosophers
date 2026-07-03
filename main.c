/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:46 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 13:49:29 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_data *data)
{
	int		i;

	i = 0;
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->stop_mutex);
	while (i < data->forks_mx_initialised)
		pthread_mutex_destroy(&data->forks[i++]);
	i = 0;
	while (i < data->eating_mx_initialised)
		pthread_mutex_destroy(&data->philos[i++].eating_mutex);
	free(data->forks);
	free(data->philos);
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
	if (data->meals_to_eat == 0)
		return (0);
	return (1);
}

int	main(int argc, char *argv[])
{
	int			i;
	int			exit_status;
	t_data		data;

	i = 0;
	exit = 0;
	if (argc < 5 || argc > 6)
		return (1);
	memset(&data, 0, sizeof(t_data));
	if (!validate_input_and_init(argv, &data))
		return (1);
	if (pthread_mutex_init(&data.print_lock, NULL))
		return (1);
	if (pthread_mutex_init(&data.stop_mutex, NULL))
	{
		pthread_mutex_destroy(&data.print_lock);
		return (1);
	}
	if (!init_forks_and_philos(&data))
	{
		cleanup(&data);
		return (1);
	}
	data.start_time = get_time();
	while (i < data.n_philos)
	{
		data.philos[i].last_eaten = data.start_time;
		if (pthread_create(
				&data.philos[i].thread, NULL, philo, &data.philos[i]))
		{
			set_stopped(&data);
			exit_status = 1;
			break ;
		}
		i++;
	}
	monitor(&data);
	while (i)
		pthread_join(data.philos[--i].thread, NULL);
	cleanup(&data);
	return (exit_status);
}
