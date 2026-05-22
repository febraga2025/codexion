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

static void	print_missing_args(int argc)
{
	static const char	*arg_names[8] = {
		"number_of_coders", "time_to_burnout", "time_to_compile",
		"time_to_debug", "time_to_refactor", "number_of_compiles_required",
		"dongle_cooldown", "scheduler"
	};
	int					i;

	printf("Missing argument(s):");
	i = argc - 1;
	while (i < 8)
	{
		printf(" <%s>", arg_names[i]);
		i++;
	}
	printf("\n");
}

static int	validate_input(int argc, char **argv, t_data *data)
{
	if (argc != 9)
	{
		if (argc < 9)
			print_missing_args(argc);
		else
			printf("Too many arguments.\n");
		return (0);
	}
	if (!init_data_args(data, argv, argc))
		return (printf("Error: invalid argument values.\n"), 0);
	if (!init_all(data))
		return (printf("Error: initialization failed.\n"), 0);
	return (1);
}

static void	init_last_compile_times(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		data->coders[i].last_compile_time = data->start_time;
		i++;
	}
}

static void	run_simulation(t_data *data)
{
	int	i;

	pthread_create(&data->monitor, NULL, monitor_routine, data);
	i = 0;
	while (i < data->num_coders)
	{
		pthread_create(&data->coders[i].thread, NULL, coder_routine,
			&data->coders[i]);
		i++;
	}
	pthread_join(data->monitor, NULL);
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

	if (!validate_input(argc, argv, &data))
		return (1);
	data.start_time = get_current_time();
	init_last_compile_times(&data);
	run_simulation(&data);
	printf("Simulation finished.\n");
	cleanup_all(&data);
	return (0);
}
