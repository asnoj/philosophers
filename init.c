/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 23:39:05 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:05:20 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	assign_forks(t_philo *philo, t_table *table, int position)
{
	(void)philo;
	if (position % 2 == 0)
	{
		table->philos[position].first_fork = &table->forks[position];
		table->philos[position].second_fork = &table->forks
		[(position + 1) % table->philo_nbr];
	}
	else
	{
		table->philos[position].first_fork = &table->forks
		[(position + 1) % table->philo_nbr];
		table->philos[position].second_fork = &table->forks[position];
	}
}

static void	philo_init(t_table *table)
{
	int	i;

	i = -1;
	while (++i < table->philo_nbr)
	{
		table->philos[i].full = false;
		table->philos[i].table = table;
		table->philos[i].id = i + 1;
		table->philos[i].meals_counter = 0;
		table->philos[i].last_meal_time = table->start_simulation;
		assign_forks(&table->philos[i], table, i);
		safe_mutex_handle(&table->philos[i].philo_mutex, INIT);
	}
}

void	data_init(t_table *table)
{
	int	i;

	i = -1;
	table->end_simulation = false;
	table->all_threads_ready = false;
	table->threads_running_nbr = 0;
	safe_mutex_handle(&table->table_mutex, INIT);
	safe_mutex_handle(&table->write_mutex, INIT);
	table->forks = safe_malloc(sizeof(t_fork) * table->philo_nbr);
	table->philos = safe_malloc(sizeof(t_philo) * table->philo_nbr);
	while (++i < table->philo_nbr)
	{
		safe_mutex_handle(&table->forks[i].fork, INIT);
		table->forks[i].fort_id = i;
	}
	philo_init(table);
}
