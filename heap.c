/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/05/13 19:12:20 by username         #+#    #+#              */
/*   Updated: 2026/05/14 18:49:36 by febraga-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap_nodes(t_coder **heap, int i, int j)
{
	t_coder	*temp;

	temp = heap[i];
	heap[i] = heap[j];
	heap[j] = temp;
}

int	priority(t_coder *a, t_coder *b, int scheduler)
{
	if (scheduler == 1)
		return (a->request_seq < b->request_seq);
	if (a->deadline == b->deadline)
		return (a->request_seq < b->request_seq);
	return (a->deadline < b->deadline);
}

void	sift_down(t_dongle *dongle, int i)
{
	int	f_left;
	int	f_right;
	int	s_child;

	f_left = i * 2 + 1;
	while (f_left < dongle->heap_size)
	{
		f_right = i * 2 + 2;
		s_child = f_left;
		if (f_right < dongle->heap_size
			&& priority(dongle->heap[f_right], dongle->heap[f_left],
				dongle->scheduler))
			s_child = f_right;
		if (priority(dongle->heap[s_child], dongle->heap[i],
				dongle->scheduler))
		{
			swap_nodes(dongle->heap, i, s_child);
			i = s_child;
			f_left = i * 2 + 1;
		}
		else
			break ;
	}
}

void	heap_push(t_dongle *dongle, t_coder *new_coder)
{
	int		i;
	int		p;
	t_coder	*temp;

	new_coder->deadline = new_coder->last_compile_time
		+ new_coder->data->time_to_burnout;
	new_coder->request_seq = dongle->request_counter;
	dongle->request_counter++;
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
			break ;
	}
}

t_coder	*heap_pop(t_dongle *dongle)
{
	t_coder	*top;

	if (dongle->heap_size == 0)
		return (NULL);
	top = dongle->heap[0];
	dongle->heap[0] = dongle->heap[dongle->heap_size - 1];
	dongle->heap_size--;
	sift_down(dongle, 0);
	return (top);
}
