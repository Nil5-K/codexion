/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 00:00:13 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/11 09:33:56 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_coder *coder, const char *msg)
{
	pthread_mutex_lock(&coder->sim->log_mutex);
	if (!coder->sim->stopped)
		printf("%lld %d %s\n", elapsed_time(coder->sim), coder->id, msg);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}

void	log_burnout_msg(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->log_mutex);
	coder->sim->stopped = 1;
	printf("%lld %d burned out\n", elapsed_time(coder->sim), coder->id);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}

int	is_stopped(t_simulation *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->log_mutex);
	stopped = sim->stopped;
	pthread_mutex_unlock(&sim->log_mutex);
	return (stopped);
}
