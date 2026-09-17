/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 00:02:30 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 16:01:29 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*cycle(void *data)
{
	t_coder	*coder;

	coder = (t_coder *)data;
	acquire_dongles(coder);
	coder->state = COMPILING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_compile * 1000);
	coder->state = DEBUGGING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_debug * 1000);
	coder->state = REFACTORING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_refactor * 1000);
	pthread_mutex_unlock(&coder->left->mutex);
	pthread_mutex_unlock(&coder->right->mutex);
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
	while (i < sim->params.number_of_coders)
	{
		pthread_create(&sim->coders[i].thread, NULL, cycle, &sim->coders[i]);
		i ++;
	}
	join_coders(sim);
}
