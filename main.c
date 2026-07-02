/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:46 by abisani           #+#    #+#             */
/*   Updated: 2026/07/02 18:12:08 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup(t_data *data)
{
	int		i;

	i = 0;
	// MAKE SURE THE MUTEXES ARE UNLOCKED BEFORE DESTROYING
	pthread_mutex_destroy(&data->print_lock);
	while (i < data->forks_initialised)
		pthread_mutex_destroy(&data->forks[i++]);
	// free arrays
	free(data->forks);
	free(data->philos);
	// Make sure threads are dead?
}

// initialize
// handle errors
// run the monitor
// 		should the monitor initialize first?
// cleanup threads and mutexes
int	main(int argc, char *argv[])
{
	int			i;
	t_data		data;
	
	// double check this
	// validate content of argvs
	if (argc != 5)
		return (1);
	i = 0;
	memset(&data, 0, sizeof(t_data));
	data.n_philos = ft_atoi(argv[1]);
	data.time_to_die = ft_atoi(argv[2]);
	data.time_to_eat = ft_atoi(argv[3]);
	data.time_to_sleep = ft_atoi(argv[4]);
	if (pthread_mutex_init(&data.print_lock, NULL))
		return (1);
	if (!init_forks_and_philos(&data))
	{
		cleanup(&data);
		return (1);
	}

	// printf("%i, %li, %li, %li\n", data.n_philos, data.time_to_die, data.time_to_eat, data.time_to_sleep);
	// printf("\nPrint fork indexes\n");
	// for (int i = 0; i < data.n_philos; i++)
	// {
	// 	printf("%i, %i\n", data.philos[i].left_fork, data.philos[i].right_fork);
	// }
	
	// loop create philos
	while (i < data.n_philos)
	{
		if(pthread_create(&data.philos[i].thread, NULL, philo, &data))
		{
			// on error, TELL THE MONITOR THAT EVERYTHING HAS TO STOP
			// join back any created threads
			while (i)
			{
				pthread_join(data.philos[i].thread, NULL);
				i++;
			}
			break ;
		}
		i++;
	}
	
	// signal end of the simulation then join all the philos back
	i = 0;
	while (i < data.n_philos)
	{
		pthread_join(data.philos[i].thread, NULL);
		i++;
	}
	// clean up
	// force mutex release?
	cleanup(&data);
	return (0);
}
