/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 22:53:47 by nkerstin          #+#    #+#             */
/*   Updated: 2026/12/09 16:30:02 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	push_request(t_coder *coder)
{
	t_request	request;

	request.coder_id = coder->id;
	if (coder->sim->params->scheduler == FIFO && coder->compiles_done == 0)
		request.key = first_ticket(coder);
	else if (coder->sim->params->scheduler == FIFO)
	{
		pthread_mutex_lock(&coder->sim->ticket_mutex);
		request.key = coder->sim->ticket_counter ++;
		pthread_mutex_unlock(&coder->sim->ticket_mutex);
	}
	else
		request.key = coder->last_compile_start
			+ coder->sim->params->time_to_burnout;
	lock_pair(coder);
	if (heap_push(&coder->left->heap, request)
		|| heap_push(&coder->right->heap, request))
		return (unlock_pair(coder), 1);
	return (unlock_pair(coder), 0);
}

static int	is_ready(t_dongle *dongle, int id)
{
	t_request	*top;

	top = heap_peek(&dongle->heap);
	return (top && top->coder_id == id
		&& !dongle->in_use && get_time_ms()
		>= dongle->available_at);
}

static int	can_take(t_coder *coder)
{
	return (is_ready(coder->left, coder->id)
		&& is_ready(coder->right, coder->id));
}

static int	one_coder(t_coder *coder)
{
	log_state(coder, LOG_HAS);
	while (!is_stopped(coder->sim))
		usleep(1000);
	return (1);
}

int	take_dongle(t_coder *coder)
{
	if (coder->left == coder->right)
		return (one_coder(coder));
	if (push_request(coder))
		return (1);
	while (1)
	{
		lock_pair(coder);
		if (can_take(coder))
		{
			heap_pop(&coder->left->heap);
			heap_pop(&coder->right->heap);
			coder->left->in_use = 1;
			coder->right->in_use = 1;
			unlock_pair(coder);
			return (log_state(coder, LOG_HAS),
				log_state(coder, LOG_HAS), 0);
		}
		unlock_pair(coder);
		usleep(300);
		if (is_stopped(coder->sim))
			return (1);
	}
}
