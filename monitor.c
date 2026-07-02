/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 20:30:39 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 00:27:58 by abisani          ###   ########.fr       */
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
	int			n_philos;
	t_philo		*philos;

	i = 0;
	n_philos = data->n_philos;
	philos = data->philos;
	while (1)
	{
		while (i < n_philos)
		{
			if (get_time() - philos[i].last_meal_time >= data->time_to_die)
			{
				set_stopped(data);
				print_phil(&philos[i], "died");
			}
			i++;	
		}
		i = 0;
	}
}
