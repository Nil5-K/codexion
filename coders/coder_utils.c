/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 22:02:36 by nkerstin          #+#    #+#             */
/*   Updated: 2026/12/09 16:28:11 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_coders(t_simulation *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&sim->coders[i].mutex);
		i ++;
	}
}

int	init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params->number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1)
			% sim->params->number_of_coders];
		sim->coders[i].last_compile_start = sim->start_time;
		sim->coders[i].compiles_done = 0;
		sim->coders[i].sim = sim;
		if (pthread_mutex_init(&sim->coders[i].mutex, NULL))
			return (destroy_coders(sim, i), 1);
		i ++;
	}
	return (0);
}

long long	first_ticket(t_coder *coder)
{
	int	n;

	n = coder->sim->params->number_of_coders;
	if (coder->id % 2)
		return ((coder->id - 1) / 2);
	return ((n + 1) / 2 + coder->id / 2 - 1);
}
