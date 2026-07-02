/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 01:13:30 by abisani           #+#    #+#             */
/*   Updated: 2026/07/02 19:09:37 by abisani          ###   ########.fr       */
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
	printf("picking up forks\n");
	// for each fork
	// lock mutex
	if(pthread_mutex_lock(&p->data->forks[p->left_fork]))
	{
		// error handling
		return ;
	}
	// if the second is not available, drop the first?
	if(pthread_mutex_lock(&p->data->forks[p->right_fork]))
	{
		// error handling
		return ;
	}
}

static void	drop_forks(t_philo *p)
{
	printf("dropping forks\n");
	if(pthread_mutex_unlock(&p->data->forks[p->left_fork]))
	{
		// error handling
		return ;
	}
	// if the second is not available, drop the first?
	if(pthread_mutex_unlock(&p->data->forks[p->right_fork]))
	{
		// error handling
		return ;
	}
}

static void	eat(t_philo *p)
{
	take_forks(p);
	printf("eating\n");
	usleep(p->data->time_to_eat);
	drop_forks(p);
}

void	*philo(void *arg)
{
	t_philo	*p = (t_philo *)arg;

	// eat
	eat(p);
	// sleep
	printf("sleeping 100K\n");
	usleep(100000);
	// think
	printf("thinking 100K\n");
	usleep(100000);
	return (NULL);
}
