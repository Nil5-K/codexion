/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 22:02:34 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/14 19:44:20 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_dongles(t_simulation *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		heap_free(&sim->dongles[i].heap);
		i ++;
	}
}

int	init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params->number_of_coders)
	{
		sim->dongles[i].available_at = 0;
		sim->dongles[i].in_use = 0;
		if (heap_init(&sim->dongles[i].heap, 2))
			return (destroy_dongles(sim, i), 1);
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL))
		{
			heap_free(&sim->dongles[i].heap);
			return (destroy_dongles(sim, i), 1);
		}
		i ++;
	}
	return (0);
}

void	lock_pair(t_coder *coder)
{
	if (coder->left < coder->right)
	{
		pthread_mutex_lock(&coder->left->mutex);
		pthread_mutex_lock(&coder->right->mutex);
	}
	else
	{
		pthread_mutex_lock(&coder->right->mutex);
		pthread_mutex_lock(&coder->left->mutex);
	}
}

void	unlock_pair(t_coder *coder)
{
	pthread_mutex_unlock(&coder->left->mutex);
	pthread_mutex_unlock(&coder->right->mutex);
}

void	release_dongle(t_coder *coder)
{
	long long	now;

	now = get_time_ms();
	pthread_mutex_lock(&coder->left->mutex);
	coder->left->in_use = 0;
	coder->left->available_at = now + coder->sim->params->dongle_cooldown;
	pthread_mutex_unlock(&coder->left->mutex);
	pthread_mutex_lock(&coder->right->mutex);
	coder->right->in_use = 0;
	coder->right->available_at = now + coder->sim->params->dongle_cooldown;
	pthread_mutex_unlock(&coder->right->mutex);
}
