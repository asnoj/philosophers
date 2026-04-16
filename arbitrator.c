/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arbitrator.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 02:51:49 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:19:51 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	all_philos_full(t_table *table)
{
	int		i;
	int		full_count;
	long	philo_nbr;

	philo_nbr = get_long(&table->table_mutex, &table->philo_nbr);
	i = -1;
	full_count = 0;
	if (-1 == get_long(&table->table_mutex, &table->nbr_limit_meals))
		return (false);
	while (++i < philo_nbr)
	{
		if (get_bool(&table->philos[i].philo_mutex, &table->philos[i].full))
			full_count++;
	}
	if (full_count == philo_nbr)
		set_bool(&table->table_mutex, &table->end_simulation, true);
	return (full_count == philo_nbr);
}

static t_table	*arbitrator_loop(t_table *table, long last_meal_time,
		long current_time)
{
	int	i;

	i = -1;
	while (!simulation_finished(table))
	{
		while (++i < table->philo_nbr)
		{
			last_meal_time = get_long(&table->philos[i].philo_mutex,
					&table->philos[i].last_meal_time);
			current_time = gettime(MILLISECOND);
			if ((current_time - last_meal_time)
				> table->time_to_die / 1000)
			{
				write_status(&table->philos[i], DIED);
				set_bool(&table->table_mutex,
					&table->end_simulation, true);
				return (NULL);
			}
		}
		i = -1;
		if (all_philos_full(table))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}

void	*dinner_arbitrator(void *data)
{
	t_table	*table;
	long	last_meal_time;
	long	current_time;

	last_meal_time = 0;
	current_time = 0;
	table = (t_table *)data;
	while (get_long(&table->table_mutex,
			&table->threads_running_nbr) < table->philo_nbr)
		;
	return (arbitrator_loop(table, last_meal_time, current_time));
}
