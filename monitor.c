/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42berlin.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 20:30:39 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 22:10:09 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	set_stopped(t_data *data)
{
	pthread_mutex_lock(&data->stop_mutex);
	data->stop_flag = 1;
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

static void	kill_philo(t_data *data, int i)
{
	pthread_mutex_lock(&data->print_lock);
	printf("%li %i %s\n",
		get_time() - data->start_time, data->philos[i].id, "died");
	set_stopped(data);
	pthread_mutex_unlock(&data->print_lock);
}

static int	check_philo(t_data *data, int *still_eating, int i)
{
	long		last_eaten;
	int			meals_eaten;

	pthread_mutex_lock(&data->philos[i].eating_mutex);
	last_eaten = data->philos[i].last_eaten;
	meals_eaten = data->philos[i].meals_eaten;
	pthread_mutex_unlock(&data->philos[i].eating_mutex);
	if (data->meals_to_eat != -1
		&& meals_eaten >= data->meals_to_eat)
		return (0);
	else if (get_time() - last_eaten >= data->time_to_die)
	{
		kill_philo(data, i);
		return (1);
	}
	if (data->meals_to_eat != -1)
		*still_eating = 1;
	return (0);
}

/*
while the simulation has not been stopped
check every philosopher for survival and satiety
*/
void	monitor(t_data *data)
{
	int			i;
	int			still_eating;

	while (!is_stopped(data))
	{
		i = 0;
		still_eating = 0;
		while (i < data->n_philos)
		{
			if (check_philo(data, &still_eating, i))
				return ;
			i++;
		}
		if (data->meals_to_eat != -1 && !still_eating)
			set_stopped(data);
		usleep(100);
	}
}
