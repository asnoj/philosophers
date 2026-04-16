/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrochet <jcrochet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 23:03:17 by jcrochet          #+#    #+#             */
/*   Updated: 2026/03/20 21:07:55 by jcrochet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*safe_malloc(size_t bytes)
{
	void	*res;

	res = malloc(bytes);
	if (!res)
		error_exit("Malloc error :c");
	return (res);
}

static void	handle_mutex_error(int status, t_opcode opcode)
{
	(void)opcode;
	if (status == 0)
		return ;
	else
		error_exit("Mutex error has occurred :c");
}

static void	handle_thread_error(int status, t_opcode opcode)
{
	(void)opcode;
	if (status == 0)
		return ;
	else
		error_exit("Thread error has occurred :c");
}

void	safe_mutex_handle(t_mtx *mutex, t_opcode opcode)
{
	if (opcode == INIT)
		handle_mutex_error(pthread_mutex_init(mutex, NULL), opcode);
	else if (opcode == DESTROY)
		handle_mutex_error(pthread_mutex_destroy(mutex), opcode);
	else if (opcode == UNLOCK)
		handle_mutex_error(pthread_mutex_unlock(mutex), opcode);
	else if (opcode == LOCK)
		handle_mutex_error(pthread_mutex_lock(mutex), opcode);
	else
		error_exit("wrong upcode for safe_mutex_error()");
}

void	safe_thread_handle(pthread_t *thread_t, void *(*foo)(void *),
		void *data, t_opcode opcode)
{
	if (opcode == DETACH)
		handle_thread_error(pthread_detach(*thread_t), opcode);
	else if (opcode == JOIN)
		handle_thread_error(pthread_join(*thread_t, NULL), opcode);
	else if (opcode == CREATE)
		handle_thread_error(pthread_create(thread_t, NULL, foo, data), opcode);
	else
		error_exit("wrong upcode for safe_thread_error()");
}
