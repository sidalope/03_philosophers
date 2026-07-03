/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 20:30:39 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 10:17:18 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	set_stopped(t_data *data)
{
	// lock stopped mutex
	pthread_mutex_lock(&data->stop_mutex);
	// set the data stopped
	data->stop_flag = 1;
	// unlock stopped mutex
	pthread_mutex_unlock(&data->stop_mutex);
}

int	is_stopped(t_data *data)
{
	int		is_stopped;

	pthread_mutex_lock(&data->stop_mutex);
	is_stopped = data->stop_flag;
	pthread_mutex_unlock(&data->stop_mutex);
	return (is_stopped);
}

void	monitor(t_data *data)
{
	int			i;
	int			still_eating;

	i = 0;
	still_eating = 0;
	while (!is_stopped(data))
	{
		while (i < data->n_philos)
		{
			// USE THE MUTEX
			if (get_time() - data->philos[i].last_eaten >= data->time_to_die)
			{
				pthread_mutex_lock(&data->print_lock);
				printf("%li %i %s\n",
					get_time() - data->start_time, data->philos[i].id, "died");
				set_stopped(data);
				pthread_mutex_unlock(&data->print_lock);
				return ;
			}
			// USE THE MUTEX
			if (data->meals_to_eat != -1
					&& data->philos[i].meals_eaten < data->meals_to_eat)
				still_eating = 1;
			i++;
		}
		if (data->meals_to_eat != -1 && !still_eating)
			set_stopped(data);
		still_eating = 0;
		i = 0;
		usleep(500);
	}
}
