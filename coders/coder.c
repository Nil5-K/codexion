/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 00:02:30 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 19:25:35 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile_refactor_debug_cycle(t_coder *coder)
{
	coder->state = COMPILING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_compile * 1000);
	coder->state = DEBUGGING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_debug * 1000);
	coder->state = REFACTORING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_refactor * 1000);
}

void	*cycle(void *data)
{
	t_coder	*coder;

	coder = (t_coder *)data;
	while (coder->sim->is_running)
	{
		acquire_dongles(coder);
		if (!coder->sim->is_running)
		{
			pthread_mutex_unlock(&coder->left->mutex);
			pthread_mutex_unlock(&coder->right->mutex);
			break ;
		}
		coder->last_compile_start = get_current_time_ms();
		compile_refactor_debug_cycle(coder);
		pthread_mutex_unlock(&coder->left->mutex);
		pthread_mutex_unlock(&coder->right->mutex);
		coder->current_compile_count ++;
	}
	return (NULL);
}

static void	init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right
			= &sim->dongles[(i + 1) % sim->params.number_of_coders];
		sim->coders[i].last_compile_start = sim->start_time;
		sim->coders[i].current_compile_count = 0;
		i++;
	}
}

static void	join_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i ++;
	}
}

void	run_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	init_coders(sim);
	pthread_create(&sim->monitor_thread, NULL, monitor_cycle, sim);
	while (i < sim->params.number_of_coders)
	{
		pthread_create(&sim->coders[i].thread, NULL, cycle, &sim->coders[i]);
		i ++;
	}
	pthread_join(sim->monitor_thread, NULL);
	join_coders(sim);
}
