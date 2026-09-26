/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 11:26:20 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 14:53:38 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_simulation	*init_sim(t_params *params)
{
	t_simulation	*sim;

	sim = malloc(sizeof(t_simulation));
	if (!sim)
		return (NULL);
	pthread_mutex_init(&sim->log_mutex, NULL);
	sim->params = *params;
	sim->start_time = get_current_time_ms();
	sim->is_running = 1;
	sim->coders = malloc(sizeof(t_coder) * params->number_of_coders);
	sim->dongles = malloc(sizeof(t_dongle) * params->number_of_coders);
	if (!sim->coders || !sim->dongles)
	{
		free_sim(sim);
		return (NULL);
	}
	init_dongles(sim);
	return (sim);
}

void	free_sim(t_simulation *sim)
{
	if (sim)
	{
		if (sim->coders)
		{
			free(sim->coders);
		}
		if (sim->dongles)
		{
			destroy_dongles(sim);
			free(sim->dongles);
		}
		pthread_mutex_destroy(&sim->log_mutex);
		free(sim);
	}
}
