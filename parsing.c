/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 23:00:25 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:04:31 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static const char	*valid_input(const char *str)
{
	int	i;
	int	len;

	len = 0;
	i = 0;
	while (str[i] && ((str[i] >= 9 && str[i] <= 13) || str[i] == ' '))
		i++;
	if (str[i] == '+')
		i++;
	if (str[i] == '-')
		error_exit("Wrong input: negative numbers not allowed");
	if (str[i] == 0)
		error_exit("Wrong input: empty number not allowed");
	return (&str[i]);
}

static long	ft_atol(const char *str)
{
	long	num;

	str = valid_input(str);
	num = 0;
	while (*str >= '0' && *str <= '9')
		num = (num * 10) + (*str++ - '0');
	if (num > INT_MAX)
		error_exit("int max is the maximum number");
	return (num);
}

void	parse_input(t_table *table, char **av)
{
	table->philo_nbr = ft_atol(av[1]);
	table->time_to_die = ft_atol(av[2]) * 1000;
	table->time_to_eat = ft_atol(av[3]) * 1000;
	table->time_to_sleep = ft_atol(av[4]) * 1000;
	if (table->time_to_die < 60000
		|| table->time_to_eat < 60000
		|| table->time_to_sleep < 60000)
		error_exit("Wrong input values :c");
	if (av[5])
		table->nbr_limit_meals = ft_atol(av[5]);
	else
		table->nbr_limit_meals = -1;
}
