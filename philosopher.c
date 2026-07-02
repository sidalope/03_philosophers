/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 01:13:30 by abisani           #+#    #+#             */
/*   Updated: 2026/07/02 19:41:40 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// Attempting  to  relock  the  mutex causes deadlock. If a
//        thread attempts to unlock a mutex that it has not  locked  or  a  mutex
//        which is unlocked, undefined behavior results.
// If  successful,  the  pthread_mutex_lock()  and  pthread_mutex_unlock()
//        functions  shall  return  zero;  otherwise,  an  error  number shall be
//        returned to indicate the error.
// GET THE PHILOS TO START WITH DIFFERENT FORKS DEPENDING ON THEIR POSITION (ODD WITH LEFT, EVEN WITH RIGHT)
static void	take_forks(t_philo *p)
{
	printf("%i picking up forks\n", p->id);
	if (p->id % 2)
	{
		if (pthread_mutex_lock(&p->data->forks[p->left_fork]))
		{
			// error handling
			return ;
		}
		if (pthread_mutex_lock(&p->data->forks[p->right_fork]))
		{
			// error handling
			return ;
		}
	}
	else
	{
		if (pthread_mutex_lock(&p->data->forks[p->right_fork]))
		{
			// error handling
			return ;
		}
		if (pthread_mutex_lock(&p->data->forks[p->left_fork]))
		{
			// error handling
			return ;
		}
	}
}

static void	drop_forks(t_philo *p)
{
	printf("%i dropping forks\n", p->id);
	if(pthread_mutex_unlock(&p->data->forks[p->left_fork]))
	{
		// error handling
		return ;
	}
	if(pthread_mutex_unlock(&p->data->forks[p->right_fork]))
	{
		// error handling
		return ;
	}
}

static void	eat(t_philo *p)
{
	take_forks(p);
	printf("%i eating\n", p->id);
	usleep(p->data->time_to_eat * 1000);
	drop_forks(p);
}

void	*philo(void *arg)
{
	t_philo	*p = (t_philo *)arg;
	int	i = 0;

	while (i < 10)
	{
		// eat
		eat(p);
		// sleep
		printf("sleeping 100K\n");
		usleep(p->data->time_to_sleep);
		// think
		printf("thinking 100K\n");
		i++;
	}
	return (NULL);
}
