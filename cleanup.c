/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:33 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:35 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void cleanup_all(t_data *data)
{
    int i;

    i = 0;
    // 1. Destroy the locks, condition variables, and dongle heaps.
    while (i < data->num_coders)
    {
        pthread_mutex_destroy(&data->dongles[i].lock);
        pthread_cond_destroy(&data->dongles[i].wait_cond);
        free(data->dongles[i].heap); // Matches the malloc in init_dongle_heap.
        i++;
    }

    // 2. Destroy the global locks.
    pthread_mutex_destroy(&data->print_lock);
    pthread_mutex_destroy(&data->sim_lock);

    // 3. Free the main arrays.
    free(data->dongles);
    free(data->coders);
}