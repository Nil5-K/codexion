/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 18:56:16 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 19:02:06 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	all_compiled(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		if (sim->coders[i].current_compile_count
			< sim->params.number_of_compiles_required)
			return (0);
		i ++;
	}
	return (1);
}

void	*monitor_cycle(void *data)
{
	t_simulation	*sim;
	int				i;
	long long		current_time;

	sim = (t_simulation *)data;
	while (sim->is_running)
	{
		current_time = get_current_time_ms();
		i = 0;
		while (i < sim->params.number_of_coders)
		{
			if (current_time - sim->coders[i].last_compile_start
				> sim->params.time_to_burnout)
			{
				sim->coders[i].state = BURNED_OUT;
				log_burned_out_message(&sim->coders[i]);
				sim->is_running = 0;
			}
			i ++;
		}
		if (all_compiled(sim))
			sim->is_running = 0;
		usleep(1000);
	}
	return (NULL);
}
