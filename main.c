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

void *coder_routine(void *arg)
{
    t_coder *coder;

    coder = (t_coder *)arg;

    pthread_mutex_lock(&coder->data->print_lock);
    printf("Coder %d acordou e tem o Dongle %d e %d!\n",
            coder->id, coder->left_dongle->id, coder->right_dongle->id);
    pthread_mutex_unlock(&coder->data->print_lock);

    return (NULL); 
}

int main(int argc, char **argv)
{
    t_data data;
    int i;

    if (argc != 9)
    {
        printf("ERROR: Invalid Arguments. \n");
        return (1);
    }
    if (!init_data_args(&data, argv, argc) || !init_all(&data))
    {
        printf("Error: falha na inicializacao.\n");
        return (1);
    }
    data.start_time = get_current_time();
    i = 0;
    while(i < data.num_coders)
     {
        pthread_create(&data.coders[i].thread, NULL, coder_routine, & data.coders[i]);
        i++;
    }
    i = 0;
    while (i < data.num_coders)
    {
        pthread_join(data.coders[i].thread, NULL);
        i++;
    }
    printf("Simulacao terminada com sucesso \n");
    return (0);
}
