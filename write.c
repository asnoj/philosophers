/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 00:52:07 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 20:39:49 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	write_status(t_philo *philo, t_status status)
{
	long	timestamp;

	safe_mutex_handle(&philo->table->write_mutex, LOCK);
	timestamp = gettime(MILLISECOND) - philo->table->start_simulation;
	if (DIED == status || !simulation_finished(philo->table))
	{
		if (TAKE_FORK == status)
			printf("%-6ld %d has taken a fork\n", timestamp, philo->id);
		else if (EATING == status)
			printf("%-6ld %d is eating\n", timestamp, philo->id);
		else if (SLEEPING == status)
			printf("%-6ld %d is sleeping\n", timestamp, philo->id);
		else if (THINKING == status)
			printf("%-6ld %d is thinking\n", timestamp, philo->id);
		else if (DIED == status)
			printf("%-6ld %d died\n", timestamp, philo->id);
		else
			error_exit("wrong status for write_status()");
	}
	safe_mutex_handle(&philo->table->write_mutex, UNLOCK);
}
