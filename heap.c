/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: febraga- <febraga-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 19:12:20 by febraga-          #+#    #+#             */
/*   Updated: 2026/05/13 19:12:22 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int priority(t_coder *a, t_coder *b, int scheduler)
{
    if (scheduler == 1) // Modo FIFO
    {
        return (a->id < b->id);
    }
    else // Modo EDF
    {
        return (a->deadline < b->deadline);
    }
}

void sift_down(t_dongle *dongle, int i)
{
    int      f_left;
    int      f_right;
    int      menor_filho;
    t_coder  *temp;

    f_left = i * 2 + 1;
    while (f_left < dongle->heap_size)
    {
        f_right = i * 2 + 2;
        menor_filho = f_left;

        if (f_right < dongle->heap_size && 
            priority(dongle->heap[f_right], dongle->heap[f_left], dongle->scheduler))
            menor_filho = f_right;

        if (priority(dongle->heap[menor_filho], dongle->heap[i], dongle->scheduler))
        {
            temp = dongle->heap[i];
            dongle->heap[i] = dongle->heap[menor_filho];
            dongle->heap[menor_filho] = temp;
            i = menor_filho;
            f_left = i * 2 + 1;
        }
        else
            break;
    }
}

void heap_push(t_dongle *dongle, t_coder *new_coder)
{
    int      i;
    int      p;
    t_coder  *temp;

    new_coder->deadline = new_coder->last_compile_time + new_coder->data->time_to_burnout;
    i = dongle->heap_size;
    dongle->heap[i] = new_coder;
    dongle->heap_size++;
    while (i > 0)
    {
        p = (i - 1) / 2;
        if (priority(dongle->heap[i], dongle->heap[p], dongle->scheduler))
        {
            temp = dongle->heap[i];
            dongle->heap[i] = dongle->heap[p];
            dongle->heap[p] = temp;
            i = p;
        }
        else
            break;
    }
}

t_coder *heap_pop(t_dongle *dongle)
{
    t_coder *top;

    if (dongle->heap_size == 0)
        return (NULL);
    top = dongle->heap[0];
    dongle->heap[0] = dongle->heap[dongle->heap_size - 1];
    dongle->heap_size--;
    sift_down(dongle, 0);
    return (top);
}
