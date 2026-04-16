/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 22:50:12 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:07:41 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>  // INT_MAX
# include <pthread.h> // mutex, threads
# include <stdbool.h>
# include <stdio.h>    // printf
# include <stdlib.h>   // malloc free
# include <sys/time.h> // gettimeofday
# include <unistd.h>   // usleep

typedef struct s_table	t_table;
typedef pthread_mutex_t	t_mtx;

typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND
}	t_time_code;

typedef enum e_status
{
	TAKE_FORK,
	EATING,
	SLEEPING,
	THINKING,
	DIED
}	t_status;

typedef enum e_opcode
{
	INIT,
	DESTROY,
	UNLOCK,
	LOCK,
	DETACH,
	CREATE,
	JOIN
}			t_opcode;

typedef struct s_fork
{
	t_mtx				fork;
	int					fort_id;
}						t_fork;

typedef struct s_philo
{
	int					id;
	long				meals_counter;
	bool				full;
	long				last_meal_time;
	t_fork				*first_fork;
	t_fork				*second_fork;
	pthread_t			thread_id;
	t_mtx				philo_mutex;
	t_table				*table;
}						t_philo;

typedef struct s_table
{
	long				philo_nbr;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	long				nbr_limit_meals;
	long				start_simulation;
	bool				end_simulation;
	bool				all_threads_ready;
	long				threads_running_nbr;
	pthread_t			monitor;
	t_mtx				table_mutex;
	t_mtx				write_mutex;
	t_fork				*forks;
	t_philo				*philos;
}						t_table;

void	parse_input(t_table *table, char **av);
void	error_exit(const char	*error);
void	safe_thread_handle(pthread_t *thread_t, void *(*foo)(void *),
			void *data, t_opcode opcode);
void	safe_mutex_handle(t_mtx *mutex, t_opcode opcode);
void	*safe_malloc(size_t bytes);
void	data_init(t_table *table);
void	set_long(t_mtx *mutex, long *dest, long value);
bool	simulation_finished(t_table *table);
bool	get_bool(t_mtx *mutex, bool *value);
void	set_bool(t_mtx *mutex, bool *dest, bool value);
long	gettime(t_time_code code);
void	wait_all_philosophers(t_table *table);
void	dinner_start(t_table *table);
void	*dinner_simulation(void *data);
void	eat(t_philo *philo);
void	precise_usleep(long sleep_time, t_table *table);
void	write_status(t_philo *philo, t_status status);
void	solo_dinner_simulation(t_philo *philo);
void	*dinner_arbitrator(void *data);
long	get_long(t_mtx *mutex, long *value);
void	thinking(t_philo *philo);
void	desync_philo(t_philo *philo);
void	clear_all(t_table *table);

#endif