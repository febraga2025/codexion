/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/05/13 19:12:33 by username         #+#    #+#              */
/*   Updated: 2026/05/14 14:10:45 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	start_coder_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_create(&data->coders[i].thread, NULL, coder_routine,
			&data->coders[i]);
		i++;
	}
}

static void	join_coder_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_join(data->coders[i].thread, NULL);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_data	data;
	int		i;

	if (argc != 9 || !init_data_args(&data, argv, argc) || !init_all(&data))
	{
		printf("Error: initialization failed.\n");
		return (1);
	}
	data.start_time = get_current_time();
	i = 0;
	while (i < data.num_coders)
	{
		data.coders[i].last_compile_time = data.start_time;
		i++;
	}
	pthread_create(&data.monitor, NULL, monitor_routine, &data);
	start_coder_threads(&data);
	pthread_join(data.monitor, NULL);
	join_coder_threads(&data);
	printf("Simulation finished.\n");
	cleanup_all(&data);
	return (0);
}
