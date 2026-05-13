/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:33 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:35 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void *monitor_routine(void *arg)
{
    t_data *data = (t_data *)arg;
    int i;
    int finished_coders;
    long long time_since_last_compile;

    while (1)
    {
        i = 0;
        finished_coders = 0;
        while (i < data->num_coders)
        {
            // Lock to read coder data safely.
            pthread_mutex_lock(&data->sim_lock);

            // 1. Burnout check.
            time_since_last_compile = get_current_time() - data->coders[i].last_compile_time;
            if (time_since_last_compile >= data->time_to_burnout)
            {
                // Lock printing so this message is the last one.
                pthread_mutex_lock(&data->print_lock);
                printf("%lld %d is burned out\n", get_current_time() - data->start_time, data->coders[i].id);
                data->sim_running = 0; // Tell all threads to stop.
                pthread_mutex_unlock(&data->print_lock);
                
                pthread_mutex_unlock(&data->sim_lock);
                return (NULL); // The monitor exits.
            }

            // 2. Success check.
            if (data->coders[i].time_compiled >= data->compiles_required)
                finished_coders++;

            pthread_mutex_unlock(&data->sim_lock);
            i++;
        }

        // If the number of finished coders matches the total.
        if (finished_coders == data->num_coders)
        {
            pthread_mutex_lock(&data->sim_lock);
            data->sim_running = 0; // Stop the simulation cleanly.
            pthread_mutex_unlock(&data->sim_lock);
            return (NULL);
        }

        // Small sleep so the monitor does not waste CPU.
        usleep(1000); 
    }
    return (NULL);
}