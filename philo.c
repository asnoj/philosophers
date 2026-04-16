/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 01:15:59 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:10:51 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	eat(t_philo *philo)
{
	long	limit_meals;

	limit_meals = get_long(&philo->table->table_mutex,
			&philo->table->nbr_limit_meals);
	safe_mutex_handle(&philo->first_fork->fork, LOCK);
	write_status(philo, TAKE_FORK);
	safe_mutex_handle(&philo->second_fork->fork, LOCK);
	write_status(philo, TAKE_FORK);
	write_status(philo, EATING);
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILLISECOND));
	safe_mutex_handle(&philo->philo_mutex, LOCK);
	philo->meals_counter++;
	safe_mutex_handle(&philo->philo_mutex, UNLOCK);
	precise_usleep(philo->table->time_to_eat, philo->table);
	if (get_long(&philo->philo_mutex,
			&philo->meals_counter) >= limit_meals
		&& -1 != limit_meals)
	{
		set_bool(&philo->philo_mutex, &philo->full, true);
	}
	safe_mutex_handle(&philo->first_fork->fork, UNLOCK);
	safe_mutex_handle(&philo->second_fork->fork, UNLOCK);
}

void	solo_dinner_simulation(t_philo *philo)
{
	safe_mutex_handle(&philo->first_fork->fork, LOCK);
	write_status(philo, TAKE_FORK);
	precise_usleep(philo->table->time_to_die, philo->table);
	write_status(philo, DIED);
	safe_mutex_handle(&philo->first_fork->fork, UNLOCK);
	safe_mutex_handle(&philo->table->table_mutex, LOCK);
	philo->table->end_simulation = true;
	safe_mutex_handle(&philo->table->table_mutex, UNLOCK);
}

void	thinking(t_philo *philo)
{
	long	t_sleep;
	long	t_eat;
	long	t_think;

	write_status(philo, THINKING);
	t_sleep = get_long(&philo->table->table_mutex,
			&philo->table->time_to_sleep);
	t_eat = get_long(&philo->table->table_mutex, &philo->table->time_to_eat);
	t_think = t_sleep * 2 - t_eat;
	if (get_long(&philo->table->table_mutex, &philo->table->philo_nbr) % 2 == 0)
		return ;
	if (t_think < 0)
		t_think = 0;
	precise_usleep(t_think * 0.4, philo->table);
}
