/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisiani <abisani@student.42berlin.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 01:13:30 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 22:10:11 by abisiani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *p)
{
	if (p->id % 2)
	{
		pthread_mutex_lock(&p->data->forks[p->left_fork]);
		print_phil(p, "has taken a fork");
		pthread_mutex_lock(&p->data->forks[p->right_fork]);
		print_phil(p, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&p->data->forks[p->right_fork]);
		print_phil(p, "has taken a fork");
		pthread_mutex_lock(&p->data->forks[p->left_fork]);
		print_phil(p, "has taken a fork");
	}
}

static void	eat(t_philo *p)
{
	take_forks(p);
	pthread_mutex_lock(&p->eating_mutex);
	p->last_eaten = get_time();
	p->meals_eaten++;
	pthread_mutex_unlock(&p->eating_mutex);
	print_phil(p, "is eating");
	philo_sleep(p->data, p->data->time_to_eat);
	pthread_mutex_unlock(&p->data->forks[p->left_fork]);
	pthread_mutex_unlock(&p->data->forks[p->right_fork]);
}

/*
Let the philos wait in a non-blocking state
*/
static void	think(t_philo *p)
{
	long	think_ms;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;

	time_to_die = p->data->time_to_die;
	time_to_eat = p->data->time_to_eat;
	time_to_sleep = p->data->time_to_sleep;
	think_ms = (time_to_die - time_to_eat - time_to_sleep) / 2;
	if (think_ms > time_to_eat)
		think_ms = time_to_eat;
	if (think_ms > 0)
		philo_sleep(p->data, think_ms);
}

static void	*lock_one(t_philo *p)
{
	pthread_mutex_lock(&p->data->forks[p->left_fork]);
	print_phil(p, "has taken a fork");
	philo_sleep(p->data, p->data->time_to_die);
	pthread_mutex_unlock(&p->data->forks[p->left_fork]);
	return (NULL);
}

/*
when there is more than one philosopher overall
while the simulation runs
eat, sleep, and think forever or until sated
*/
void	*philo(void *arg)
{
	t_philo		*p;
	int			meals_to_eat;

	p = (t_philo *)arg;
	meals_to_eat = p->data->meals_to_eat;
	if (!(p->id % 2))
		usleep(p->data->time_to_eat * 1000);
	if (p->data->n_philos == 1)
		return (lock_one(p));
	while (!is_stopped(p->data))
	{
		if (meals_to_eat != -1)
		{
			if (p->meals_eaten >= meals_to_eat)
				return (NULL);
		}
		eat(p);
		print_phil(p, "is sleeping");
		philo_sleep(p->data, p->data->time_to_sleep);
		print_phil(p, "is thinking");
		think(p);
	}
	return (NULL);
}
