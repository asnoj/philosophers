/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 00:13:56 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:10:11 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	dinner_start_norm(t_table *table)
{
	safe_thread_handle(&table->monitor, dinner_arbitrator, table, CREATE);
	safe_mutex_handle(&table->table_mutex, LOCK);
	table->all_threads_ready = true;
	table->start_simulation = gettime(MILLISECOND);
	safe_mutex_handle(&table->table_mutex, UNLOCK);
}

void	dinner_start(t_table *table)
{
	int	i;

	i = -1;
	if (table->nbr_limit_meals == 0)
		return ;
	else if (table->philo_nbr == 1)
	{
		safe_mutex_handle(&table->table_mutex, LOCK);
		table->start_simulation = gettime(MILLISECOND);
		safe_mutex_handle(&table->table_mutex, UNLOCK);
		solo_dinner_simulation(&table->philos[0]);
		return ;
	}
	else
	{
		while (++i < table->philo_nbr)
			safe_thread_handle(&table->philos[i].thread_id,
				dinner_simulation, &table->philos[i], CREATE);
	}
	dinner_start_norm(table);
	i = -1;
	while (++i < table->philo_nbr)
		safe_thread_handle(&table->philos[i].thread_id, NULL, NULL, JOIN);
	safe_thread_handle(&table->monitor, NULL, NULL, JOIN);
}

void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_philosophers(philo->table);
	set_long(&philo->philo_mutex, &philo->last_meal_time,
		gettime(MILLISECOND));
	safe_mutex_handle(&philo->table->table_mutex, LOCK);
	philo->table->threads_running_nbr++;
	safe_mutex_handle(&philo->table->table_mutex, UNLOCK);
	desync_philo(philo);
	while (!simulation_finished(philo->table))
	{
		if (get_bool(&philo->philo_mutex, &philo->full))
			break ;
		eat(philo);
		write_status(philo, SLEEPING);
		precise_usleep(philo->table->time_to_sleep, philo->table);
		thinking(philo);
	}
	return (NULL);
}
