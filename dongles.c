/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   dongles.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/05/13 19:12:50 by username         #+#    #+#              */
/*   Updated: 2026/05/14 14:03:47 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	request_single_dongle(t_coder *coder, t_dongle *dongle)
{
	long long	time_passed;
	long long	time_to_wait;

	pthread_mutex_lock(&dongle->lock);
	heap_push(dongle, coder);
	while (dongle->heap[0] != coder || dongle->is_available == 0)
	{
		pthread_cond_wait(&dongle->wait_cond, &dongle->lock);
	}
	heap_pop(dongle);
	dongle->is_available = 0;
	time_passed = get_current_time() - dongle->last_released;
	pthread_mutex_unlock(&dongle->lock);
	print_status(coder, "has taken a dongle");
	if (time_passed < coder->data->dongle_cooldown)
	{
		time_to_wait = coder->data->dongle_cooldown - time_passed;
		ft_usleep(time_to_wait, coder->data);
	}
}

static void	release_single_dongle(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->is_available = 1;
	dongle->last_released = get_current_time();
	pthread_cond_broadcast(&dongle->wait_cond);
	pthread_mutex_unlock(&dongle->lock);
}

static void	wait_single_coder_end(t_coder *coder)
{
	int	running;

	while (1)
	{
		pthread_mutex_lock(&coder->data->sim_lock);
		running = coder->data->sim_running;
		pthread_mutex_unlock(&coder->data->sim_lock);
		if (!running)
			break ;
		usleep(500);
	}
}

void	request_dongles(t_coder *coder)
{
	if (coder->left_dongle == coder->right_dongle)
	{
		request_single_dongle(coder, coder->left_dongle);
		wait_single_coder_end(coder);
		return ;
	}
	if (coder->left_dongle->id < coder->right_dongle->id)
	{
		request_single_dongle(coder, coder->left_dongle);
		request_single_dongle(coder, coder->right_dongle);
	}
	else
	{
		request_single_dongle(coder, coder->right_dongle);
		request_single_dongle(coder, coder->left_dongle);
	}
}

void	release_dongles(t_coder *coder)
{
	if (coder->left_dongle == coder->right_dongle)
	{
		release_single_dongle(coder->left_dongle);
		return ;
	}
	release_single_dongle(coder->left_dongle);
	release_single_dongle(coder->right_dongle);
}
