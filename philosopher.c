/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 01:13:30 by abisani           #+#    #+#             */
/*   Updated: 2026/07/02 12:59:37 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *p)
{
	(void)p;
	printf("picking up forks");
}

static void	drop_forks(t_philo *p)
{
	(void)p;
	printf("dropping forks");
}

static void	eat(t_philo *p)
{
	(void)p;
	printf("eating");
}

void	*philo(void *arg)
{
	t_philo	*p = (t_philo *)arg;

	// pick up forks
	take_forks(p);
	// eat
	eat(p);
	// drop forks
	drop_forks(p);
	// sleep
	printf("sleeping 100K");

	usleep(100000);
	// think
	printf("thinking 100K");
	usleep(100000);
	return (NULL);
}
