/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42berlin.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:46 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 22:27:56 by abisiani         ###   ########.fr       */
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

static int	start_philo_threads(t_data *data, int *exit_status)
{
	int		i;

	i = 0;
	data->start_time = get_time();
	while (i < data->n_philos)
	{
		data->philos[i].last_eaten = data->start_time;
		if (pthread_create(
				&data->philos[i].thread, NULL, philo, &data->philos[i]))
		{
			set_stopped(data);
			*exit_status = 1;
			break ;
		}
		i++;
	}
	return (i);
}

/*
validate the number and the content of inputs
initialise all mutexes philo data structures
launch the threads
start the monitor
join back the number of threads created
cleanup
*/
int	main(int argc, char *argv[])
{
	int			i;
	int			exit_status;
	t_data		data;

	i = 0;
	exit_status = 0;
	if (argc < 5 || argc > 6)
		return (1);
	memset(&data, 0, sizeof(t_data));
	if (!validate_input_and_init(argv, &data))
		return (1);
	if (!init_forks_and_philos(&data))
	{
		cleanup(&data);
		return (1);
	}
	i = start_philo_threads(&data, &exit_status);
	monitor(&data);
	while (i)
		pthread_join(data.philos[--i].thread, NULL);
	cleanup(&data);
	return (exit_status);
}
