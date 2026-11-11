/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 08:07:56 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/11 09:33:49 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_sim(t_simulation *sim, t_params *params)
{
	memset(sim, 0, sizeof(*sim));
	sim->params = params;
	sim->coders = malloc(sizeof(t_coder) * params->number_of_coders);
	sim->dongles = malloc(sizeof(t_dongle) * params->number_of_coders);
	if (!sim->coders || !sim->dongles)
		return (free(sim->coders), free(sim->dongles), 1);
	if (pthread_mutex_init(&sim->log_mutex, NULL))
		return (free(sim->coders), free(sim->dongles), 1);
	sim->start_time = get_time_ms();
	sim->stopped = 0;
	return (0);
}

void	free_sim(t_simulation *sim)
{
	if (sim->coders)
		free(sim->coders);
	if (sim->dongles)
		free(sim->dongles);
	pthread_mutex_destroy(&sim->log_mutex);
}
