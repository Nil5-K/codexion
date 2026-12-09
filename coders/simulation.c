/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:07:56 by nkerstin          #+#    #+#             */
/*   Updated: 2026/12/09 16:30:44 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	setup_sim(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->log_mutex, NULL))
		return (1);
	if (pthread_mutex_init(&sim->ticket_mutex, NULL))
		return (pthread_mutex_destroy(&sim->log_mutex), 1);
	if (init_dongles(sim))
		return (pthread_mutex_destroy(&sim->ticket_mutex),
			pthread_mutex_destroy(&sim->log_mutex), 1);
	if (init_coders(sim))
		return (destroy_dongles(sim, sim->params->number_of_coders),
			pthread_mutex_destroy(&sim->ticket_mutex),
			pthread_mutex_destroy(&sim->log_mutex), 1);
	return (0);
}

int	init_sim(t_simulation *sim, t_params *params)
{
	memset(sim, 0, sizeof(*sim));
	sim->params = params;
	sim->ticket_counter = params->number_of_coders;
	sim->coders = malloc(sizeof(t_coder) * params->number_of_coders);
	sim->dongles = malloc(sizeof(t_dongle) * params->number_of_coders);
	sim->start_time = get_time_ms();
	if (!sim->coders || !sim->dongles || setup_sim(sim))
		return (free(sim->coders), free(sim->dongles), 1);
	return (0);
}

void	free_sim(t_simulation *sim)
{
	destroy_coders(sim, sim->params->number_of_coders);
	destroy_dongles(sim, sim->params->number_of_coders);
	pthread_mutex_destroy(&sim->log_mutex);
	pthread_mutex_destroy(&sim->ticket_mutex);
	free(sim->coders);
	free(sim->dongles);
}

int	start_sim(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params->number_of_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_cycle, &sim->coders[i]))
			return (set_stopped(sim), join_coders(sim, i), 1);
		i ++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_cycle, sim))
		return (set_stopped(sim),
			join_coders(sim, sim->params->number_of_coders), 1);
	return (0);
}

void	join_sim(t_simulation *sim)
{
	pthread_join(sim->monitor, NULL);
	join_coders(sim, sim->params->number_of_coders);
}
