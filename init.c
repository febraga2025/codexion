/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:58 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:59 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int init_dongles(t_data *data)
{
    int i;

    data->dongles = malloc(sizeof(t_dongle) * data->num_coders);
    if (!data->dongles)
        return (0);
    i = 0;
    while(i < data->num_coders)
    {
        data->dongles[i].id = i;
        data->dongles[i].is_available = 1;
        data->dongles[i].last_released = 0;

        if (pthread_mutex_init(&data->dongles[i].lock, NULL) != 0)
            return (0);
        if (pthread_cond_init(&data->dongles[i].wait_cond, NULL) != 0)
            return (0);
        i++;
    }
    return (1);
}

int init_coders(t_data *data)
{
    int i;
    data->coders = malloc(sizeof(t_coder) * data->num_coders);
    if (!data->coders)
        return (0);
    i = 0;
    while (i < data->num_coders)
    {
        data->coders[i].id = i + 1;
        data->coders[i].time_compiled = 0;
        data->coders[i].last_compile_time = 0;
        data->coders[i].data = data;

        data->coders[i].left_dongle = &data->dongles[i];
        data->coders[i].right_dongle = &data->dongles[(i + 1) % data->num_coders];
        if (!init_dongles_heap(&data->dongles[i], data->num_coders))
            return 0;
        i++;
    }
    return (1);
}

int init_all(t_data *data)
{
    data->sim_running = 1;

    if (pthread_mutex_init(&data->print_lock, NULL) != 0)
        return (0);
    if (pthread_mutex_init(&data->sim_lock, NULL) != 0)
        return (0);
    
    if (!init_dongles(data))
        return(0);        
    if (!init_coders(data))
        return(0);
}

static int init_dongle_heap(t_dongle *dongle, int capacity)
{
    int i;
    i = 0;
    
    dongle->heap = malloc(sizeof(t_coder *) * capacity);
    if (!dongle->heap)
        return NULL;
    while (i < capacity)
    {
            dongle->heap[i] = NULL;
            i++;
    }
    dongle->heap_size = 0;
    return (1);
 
}
