/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:50 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:51 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

// Helper function to print safely and show elapsed time.
static void print_status(t_coder *coder, char *status)
{
    long long timestamp;

    pthread_mutex_lock(&coder->data->print_lock);
    // Only print while the simulation is still running.
    if (coder->data->sim_running) 
    {
        timestamp = get_current_time() - coder->data->start_time;
        printf("%lld %d %s\n", timestamp, coder->id, status);
    }
    pthread_mutex_unlock(&coder->data->print_lock);
}

void *coder_routine(void *arg)
{
    t_coder *coder = (t_coder *)arg;
    t_data  *data = coder->data;

    while (1)
    {
        // 1. Check whether the routine should stop.
        pthread_mutex_lock(&data->sim_lock);
        if (!data->sim_running || coder->time_compiled >= data->compiles_required)
        {
            pthread_mutex_unlock(&data->sim_lock);
            break;
        }
        pthread_mutex_unlock(&data->sim_lock);

        // 2. Request the tools (dongles).
        request_dongles(coder);

        // A) Save the exact time. This resets the burnout timer.
        coder->last_compile_time = get_current_time();
        
        // B) Report the action and spend the compile time.
        print_status(coder, "is compiling");
        ft_usleep(data->time_to_compile, data);
        
        // C) Count one more successful compile.
        coder->time_compiled++;

        // 4. Release the tools for the others.
        release_dongles(coder);

        // If the goal is not reached yet, debug and refactor.
        if (coder->time_compiled < data->compiles_required)
        {
            print_status(coder, "is debugging");
            ft_usleep(data->time_to_debug, data);
        
            // --- 6. REFACTOR ---
            print_status(coder, "is refactoring");
            ft_usleep(data->time_to_refactor, data);
        }
    }
    return (NULL);
}