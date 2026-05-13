/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:50 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:51 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

static void request_single_dongle(t_coder *coder, t_dongle *dongle)
{
    long long time_passed;
    long long time_to_wait;

    pthread_mutex_lock(&dongle->lock);

    heap_push(dongle, coder);

    while (dongle->heap[0] != coder || dongle->is_available == 0)
    {
        pthread_cond_wait(&dongle->wait_cond, &dongle->lock);
    }

    heap_pop(dongle);
    dongle->is_available = 0;
    
    // Measure how much time has passed since the last release.
    time_passed = get_current_time() - dongle->last_released;
    
    pthread_mutex_unlock(&dongle->lock);

    // If the dongle is still "hot", wait for the remaining cooldown.
    if (time_passed < coder->data->dongle_cooldown)
    {
        time_to_wait = coder->data->dongle_cooldown - time_passed;
        ft_usleep(time_to_wait, coder->data);
    }
}

static void release_single_dongle(t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->lock);

    dongle->is_available = 1;
    
    // Record the exact time when it was released.
    dongle->last_released = get_current_time();
    
    pthread_cond_broadcast(&dongle->wait_cond);

    pthread_mutex_unlock(&dongle->lock);
}


void request_dongles(t_coder *coder)
{
    // Special case: the lone coder.
    if (coder->left_dongle == coder->right_dongle)
    {
        request_single_dongle(coder, coder->left_dongle);
        
        // Hold the only dongle until the simulation stops.
        while (coder->data->sim_running)
        {
            usleep(500);
        }
        return;
    }

    // Standard ordering rule to avoid deadlock.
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

void release_dongles(t_coder *coder)
{
    // Special case: the lone coder.
    if (coder->left_dongle == coder->right_dongle)
    {
        release_single_dongle(coder->left_dongle);
        return;
    }

    // Release both normally.
    release_single_dongle(coder->left_dongle);
    release_single_dongle(coder->right_dongle);
}