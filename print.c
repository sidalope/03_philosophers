/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/02 19:46:32 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 13:46:54 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_phil(t_philo *p, char *str)
{
	long	ms;

	ms = 0;
	pthread_mutex_lock(&p->data->print_lock);
	if (!is_stopped(p->data))
	{
		ms = get_time() - p->data->start_time;
		printf("%li %i %s\n", ms, p->id, str);
	}
	pthread_mutex_unlock(&p->data->print_lock);
}
