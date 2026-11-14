/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 11:19:08 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/14 01:39:12 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_burned_out(t_coder *coder)
{
	long long	last_compile_start;

	pthread_mutex_lock(&coder->mutex);
	last_compile_start = coder->last_compile_start;
	pthread_mutex_unlock(&coder->mutex);
	return (get_time_ms() - last_compile_start
		>= coder->sim->params->time_to_burnout);
}

static int	is_done(t_coder *coder)
{
	int	compiles_done;

	pthread_mutex_lock(&coder->mutex);
	compiles_done = coder->compiles_done;
	pthread_mutex_unlock(&coder->mutex);
	return (compiles_done >= coder->sim->params->number_of_compiles_required);
}

void	*monitor_cycle(void *arg)
{
	t_simulation	*sim;
	int				i;
	int				done;

	sim = (t_simulation *) arg;
	while (!is_stopped(sim))
	{
		usleep(1000);
		i = 0;
		done = 0;
		while (i < sim->params->number_of_coders)
		{
			if (is_burned_out(&sim->coders[i]))
				return (log_burnout_msg(&sim->coders[i]), NULL);
			done += is_done(&sim->coders[i]);
			i ++;
		}
		if (done == sim->params->number_of_coders)
			return (set_stopped(sim), NULL);
	}
	return (NULL);
}
