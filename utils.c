/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abisani <abisani@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 23:04:38 by abisani           #+#    #+#             */
/*   Updated: 2026/07/03 12:07:48 by abisani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
	{
		return (c);
	}
	return (0);
}

long	get_time(void)
{
	long			time;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	time = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	return (time);
}

void	philo_sleep(t_data *data, long sleep_ms)
{
	long	start_time;

	start_time = get_time();
	while (get_time() - start_time < sleep_ms)
	{
		if (is_stopped(data))
			break ;
		usleep(100);
	}
}

static int	skip_whitespace(const char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ' || str[i] == '\n' || str[i] == '\t'
		|| str[i] == '\v' || str[i] == '\f' || str[i] == '\r')
		i++;
	return (i);
}

int	philo_atoi(const char *str)
{
	long	integer;
	int		i;
	int		minus;

	i = skip_whitespace(str);
	integer = 0;
	minus = 0;
	if (str[i] == '-')
		minus = 1;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] < '0' || str[i] > '9')
		return (-1);
	while (str[i] >= '0' && str[i] <= '9')
	{
		integer = integer * 10 + (str[i++] - '0');
		if (integer > 2147483647)
			return (-1);
	}
	if (str[i])
		return (-1);
	if (minus)
		integer *= -1;
	return ((int)integer);
}
