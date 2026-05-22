/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   routine.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/05/13 19:12:50 by username         #+#    #+#              */
/*   Updated: 2026/05/14 14:10:54 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_status(t_coder *coder, char *status)
{
	long long	timestamp;

	pthread_mutex_lock(&coder->data->sim_lock);
	if (coder->data->sim_running)
	{
		pthread_mutex_lock(&coder->data->print_lock);
		timestamp = get_current_time() - coder->data->start_time;
		printf("%lld %d %s\n", timestamp, coder->id, status);
		pthread_mutex_unlock(&coder->data->print_lock);
	}
	pthread_mutex_unlock(&coder->data->sim_lock);
}

static void	do_compile_cycle(t_coder *coder, t_data *data)
{
	request_dongles(coder);
	pthread_mutex_lock(&data->sim_lock);
	coder->last_compile_time = get_current_time();
	pthread_mutex_unlock(&data->sim_lock);
	print_status(coder, "is compiling");
	ft_usleep(data->time_to_compile, data);
	pthread_mutex_lock(&data->sim_lock);
	coder->time_compiled++;
	pthread_mutex_unlock(&data->sim_lock);
	release_dongles(coder);
}

static void	do_post_compile_work(t_coder *coder, t_data *data)
{
	int	should_work;

	should_work = 0;
	pthread_mutex_lock(&data->sim_lock);
	if (coder->time_compiled < data->compiles_required)
		should_work = 1;
	pthread_mutex_unlock(&data->sim_lock);
	if (should_work)
	{
		print_status(coder, "is debugging");
		ft_usleep(data->time_to_debug, data);
		print_status(coder, "is refactoring");
		ft_usleep(data->time_to_refactor, data);
	}
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_data	*data;

	coder = (t_coder *) arg;
	data = coder->data;
	while (1)
	{
		pthread_mutex_lock(&data->sim_lock);
		if (!data->sim_running
			|| coder->time_compiled >= data->compiles_required)
		{
			pthread_mutex_unlock(&data->sim_lock);
			break ;
		}
		pthread_mutex_unlock(&data->sim_lock);
		do_compile_cycle(coder, data);
		do_post_compile_work(coder, data);
	}
	return (NULL);
}
