/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:41 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:42 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long get_current_time(void)
{
    struct timeval tv;
    long long   time_in_ms;

    gettimeofday(&tv, NULL);
    time_in_ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);

    return (time_in_ms);
}

void ft_usleep(long long time_in_ms, t_data *data)
{
    long long start;

    start = get_current_time();

    while((get_current_time() - start) < time_in_ms)
    {
        pthread_mutex_lock(&data->sim_lock);
        if (data->sim_running == 0)
        {
            pthread_mutex_unlock(&data->sim_lock);
            break;
        }
        pthread_mutex_unlock(&data->sim_lock);
        usleep(500);
    }
}
