/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 02:40:26 by jcrochet          #+#    #+#             */
/*   Updated: 2026/01/15 18:29:21 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	clear_all(t_table *table)
{
	int	i;

	i = -1;
	while (++i < table->philo_nbr)
		safe_mutex_handle(&table->forks[i].fork, DESTROY);
	i = -1;
	while (++i < table->philo_nbr)
		safe_mutex_handle(&table->philos[i].philo_mutex, DESTROY);
	safe_mutex_handle(&table->table_mutex, DESTROY);
	safe_mutex_handle(&table->write_mutex, DESTROY);
	free(table->forks);
	free(table->philos);
}
