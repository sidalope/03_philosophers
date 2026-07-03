/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 00:55:23 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 13:50:26 by abisani          ###   ########.fr       */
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

int	init_forks_and_philos(t_data *data)
{
	if (!init_philos(data) || !init_forks(data))
		return (0);
	return (1);
}
