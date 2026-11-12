/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 22:02:34 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/12 22:07:03 by nkerstin         ###   ########.fr       */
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
