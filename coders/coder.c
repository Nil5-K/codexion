/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 11:16:13 by nkerstin          #+#    #+#             */
/*   Updated: 2026/12/09 16:31:19 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	join_coders(t_simulation *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i ++;
	}
}

void	*coder_cycle(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	while (!is_stopped(coder->sim))
	{
		if (take_dongle(coder))
			break ;
		pthread_mutex_lock(&coder->mutex);
		coder->last_compile_start = get_time_ms();
		pthread_mutex_unlock(&coder->mutex);
		log_state(coder, LOG_COMPILING);
		if (sleep_ms(coder->sim, coder->sim->params->time_to_compile))
			return (release_dongle(coder), NULL);
		pthread_mutex_lock(&coder->mutex);
		coder->compiles_done ++;
		pthread_mutex_unlock(&coder->mutex);
		log_state(coder, LOG_DEBUGGING);
		release_dongle(coder);
		if (sleep_ms(coder->sim, coder->sim->params->time_to_debug))
			return (NULL);
		log_state(coder, LOG_REFACTORING);
		if (sleep_ms(coder->sim, coder->sim->params->time_to_refactor))
			return (NULL);
	}
	return (NULL);
}
