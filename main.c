/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:46 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 09:12:59 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_data *data)
{
	int		i;

	i = 0;
	// MAKE SURE THE MUTEXES ARE UNLOCKED BEFORE DESTROYING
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

int	main(int argc, char *argv[])
{
	int			i;
	t_data		data;
	
	// double check this
	// validate content of argvs
	if (argc < 5 || argc > 6)
		return (1);
	i = 0;
	memset(&data, 0, sizeof(t_data));
	data.n_philos = ft_atoi(argv[1]);
	data.time_to_die = ft_atoi(argv[2]);
	data.time_to_eat = ft_atoi(argv[3]);
	data.time_to_sleep = ft_atoi(argv[4]);
	data.meals_to_eat = -1;
	if (argv[5])
		data.meals_to_eat = ft_atoi(argv[5]);
	if (data.meals_to_eat == 0)
		return (0);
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
		if(pthread_create(&data.philos[i].thread, NULL, philo, &data.philos[i]))
		{
			// on error, TELL THE MONITOR THAT EVERYTHING HAS TO STOP
			// join back any created threads
			while (i)
				pthread_join(data.philos[--i].thread, NULL);
			break ;
		}
		i++;
	}
	monitor(&data);
	// signal end of the simulation then join all the philos back
	i = 0;
	while (i < data.n_philos)
	{
		pthread_join(data.philos[i].thread, NULL);
		i++;
	}
	cleanup(&data);
	return (0);
}
