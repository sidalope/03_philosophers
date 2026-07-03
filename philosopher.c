/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 01:13:30 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 10:18:41 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// Attempting  to  relock  the  mutex causes deadlock. If a
//        thread attempts to unlock a mutex that it has not  locked  or  a  mutex
//        which is unlocked, undefined behavior results.
// If  successful,  the  pthread_mutex_lock()  and  pthread_mutex_unlock()
//        functions  shall  return  zero;  otherwise,  an  error  number shall be
//        returned to indicate the error.
static void	take_forks(t_philo *p)
{
	if (p->id % 2)
	{
		if (pthread_mutex_lock(&p->data->forks[p->left_fork]))
		{
			// error handling
			return ;
		}
		print_phil(p, "has taken a fork");
		// if (is_stopped(p->data))
		// {
		// 	pthread_mutex_unlock(&p->data->forks[p->left_fork]);
		// 	return ;
		// }
		if (pthread_mutex_lock(&p->data->forks[p->right_fork]))
		{
			// error handling
			return ;
		}
		print_phil(p, "has taken a fork");
	}
	else
	{
		if (pthread_mutex_lock(&p->data->forks[p->right_fork]))
		{
			// error handling
			return ;
		}
		print_phil(p, "has taken a fork");
		// if (is_stopped(p->data))
		// {
		// 	pthread_mutex_unlock(&p->data->forks[p->right_fork]);
		// 	return ;
		// }
		if (pthread_mutex_lock(&p->data->forks[p->left_fork]))
		{
			// error handling
			return ;
		}
		print_phil(p, "has taken a fork");
	}
}

static void	drop_forks(t_philo *p)
{
	if(pthread_mutex_unlock(&p->data->forks[p->left_fork]))
	{
		// error handling
		return ;
	}
	print_phil(p, "has dropped a fork");
	if(pthread_mutex_unlock(&p->data->forks[p->right_fork]))
	{
		// error handling
		return ;
	}
	print_phil(p, "has dropped a fork");
}

// ADD EVER HANDLING TO MUTEX LOCKING AND UNLOCKING
static void	eat(t_philo *p)
{
	take_forks(p);
	// if (is_stopped(p->data))
	// {
	// 	drop_forks(p);
	// 	return ;
	// }
	pthread_mutex_lock(&p->eating_mutex);
	p->last_eaten = get_time();
	p->meals_eaten++;
	pthread_mutex_unlock(&p->eating_mutex);
	print_phil(p, "is eating");
	usleep(p->data->time_to_eat * 1000);
	drop_forks(p);
}

void	*philo(void *arg)
{
	int			i;
	t_philo		*p;
	int			meals_to_eat;
	
	i = 0;
	p = (t_philo *)arg;
	meals_to_eat = p->data->meals_to_eat;
	while (!is_stopped(p->data))
	{
		if (meals_to_eat != -1)
		{
			// FIX MEEEE
			// And use the mutex
			if (p->meals_eaten >= meals_to_eat)
				return (NULL);
		}
		eat(p);
		print_phil(p, "is sleeping");
		usleep(p->data->time_to_sleep * 1000);
		print_phil(p, "is thinking");
		i++;
	}
	return (NULL);
}
