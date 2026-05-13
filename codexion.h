/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:11:58 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:08 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef CODEXION_H
# define CODEXION_H

#include <pthread.h>
#include <sys/time.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

typedef struct s_coder t_coder;

typedef struct s_dongle
{
    int             id;
    int             is_available;
    long long       last_released;
    pthread_mutex_t lock;
    pthread_cond_t  wait_cond;
    t_coder         **heap;
    int             scheduler;
    int             heap_size;
} t_dongle;

struct s_coder { 
    int         id;
    int         time_compiled;
    long long   last_compile_time;
    long long   deadline;

    t_dongle    *left_dongle;
    t_dongle    *right_dongle;
    struct s_data *data;
    pthread_t   thread;
};

typedef struct s_data {
    int num_coders;
    long long   time_to_burnout;
    long long   time_to_compile;
    long long   time_to_debug;
    long long   time_to_refactor;
    int         compiles_required;
    long long   dongle_cooldown;
    int         scheduler;
    long long   start_time;
    int         sim_running;
    
    pthread_mutex_t sim_lock;
    pthread_mutex_t print_lock;
    pthread_t       monitor;

    t_dongle        *dongles;
    t_coder         *coders;
} t_data;

int       init_data_args(t_data *data, char **argv, int argc);
int       init_all(t_data *data);
long long get_current_time(void);
void      ft_usleep(long long time_in_ms, t_data *data);
void request_dongles(t_coder *coder);
void release_dongles(t_coder *coder);
void *monitor_routine(void *arg);
void *coder_routine(void *arg);
void heap_push(t_dongle *dongle, t_coder *new_coder);
void cleanup_all(t_data *data);
t_coder *heap_pop(t_dongle *dongle);

#endif
