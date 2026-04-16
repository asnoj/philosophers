/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 23:06:09 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:03:48 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	gettime(t_time_code code)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		error_exit("gettimeofday error :c");
	if (code == SECOND)
		return (tv.tv_sec + (tv.tv_usec / 1000000));
	else if (code == MILLISECOND)
		return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
	else if (code == MICROSECOND)
		return ((tv.tv_sec * 1000000) + tv.tv_usec);
	else
		error_exit("Wrong time code :c");
	return (1420);
}

void	precise_usleep(long sleep_time, t_table *table)
{
	long	start_time;
	long	elapsed;
	long	remaining;

	start_time = gettime(MICROSECOND);
	while (1)
	{
		elapsed = gettime(MICROSECOND) - start_time;
		if (elapsed >= sleep_time)
			break ;
		if (simulation_finished(table))
			break ;
		remaining = sleep_time - elapsed;
		if (remaining > 10000)
			usleep(remaining / 2);
		else if (remaining > 1000)
			usleep(500);
	}
}

void	error_exit(const char	*error)
{
	printf("%s\n", error);
	exit(EXIT_FAILURE);
}
