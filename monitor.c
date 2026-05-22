/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/05/13 19:12:33 by username         #+#    #+#              */
/*   Updated: 2026/05/14 18:45:29 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_burned_out(t_data *data, int i)
{
	if (get_current_time() - data->coders[i].last_compile_time
		< data->time_to_burnout)
		return (0);
	return (1);
}

static void	print_burned_out(t_data *data, int i)
{
	pthread_mutex_lock(&data->sim_lock);
	if (data->sim_running)
	{
		data->sim_running = 0;
		pthread_mutex_lock(&data->print_lock);
		printf("%lld %d burned out\n",
			get_current_time() - data->start_time, data->coders[i].id);
		pthread_mutex_unlock(&data->print_lock);
	}
	pthread_mutex_unlock(&data->sim_lock);
}

static int	all_coders_finished(t_data *data)
{
	int	i;
	int	finished;

	finished = 1;
	pthread_mutex_lock(&data->sim_lock);
	i = 0;
	while (i < data->num_coders)
	{
		if (data->coders[i].time_compiled < data->compiles_required)
		{
			finished = 0;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&data->sim_lock);
	return (finished);
}

static int	check_death(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_lock(&data->sim_lock);
		if (data->coders[i].time_compiled < data->compiles_required
			&& is_burned_out(data, i))
		{
			pthread_mutex_unlock(&data->sim_lock);
			print_burned_out(data, i);
			return (1);
		}
		pthread_mutex_unlock(&data->sim_lock);
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *) arg;
	while (1)
	{
		if (all_coders_finished(data))
		{
			pthread_mutex_lock(&data->sim_lock);
			data->sim_running = 0;
			pthread_mutex_unlock(&data->sim_lock);
			return (NULL);
		}
		if (check_death(data))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
