/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:33 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:35 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int argc, char **argv)
{
    t_data data;
    int i;

    // 1. Initialize everything
    if (argc != 9 || !init_data_args(&data, argv, argc) || !init_all(&data))
    {
        printf("Error: initialization failed.\n");
        return (1);
    }

    // 2. Set the start time for everyone
    data.start_time = get_current_time();
    i = 0;
    while(i < data.num_coders)
    {
        data.coders[i].last_compile_time = data.start_time; // Initial timestamp.
        i++;
    }

    // 3. Create the monitor thread
    pthread_create(&data.monitor, NULL, monitor_routine, &data);

    // 4. Create the coder threads
    i = 0;
    while(i < data.num_coders)
    {
        pthread_create(&data.coders[i].thread, NULL, coder_routine, &data.coders[i]);
        i++;
    }

    // 5. Wait for the simulation to end (monitor and coders)
    pthread_join(data.monitor, NULL);
    i = 0;
    while (i < data.num_coders)
    {
        pthread_join(data.coders[i].thread, NULL);
        i++;
    }

    printf("Simulation finished.\n");
    cleanup_all(&data);

    return (0);
}
