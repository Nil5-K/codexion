/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tests_nodongle.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 14:27:26 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 14:28:51 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*test_cycle(void *data)
{
	t_coder	*coder;

	coder = (t_coder *)data;
	coder->state = COMPILING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_compile * 1000);
	coder->state = DEBUGGING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_debug * 1000);
	coder->state = REFACTORING;
	log_is_message(coder);
	usleep((long) coder->sim->params.time_to_refactor * 1000);
	return (NULL);
}

void	run_one_coder_test(t_simulation *sim)
{
	t_coder		*coder;

	coder = malloc(sizeof(t_coder));
	coder->id = 0;
	coder->sim = sim;
	pthread_create(&coder->thread, NULL, test_cycle, coder);
	pthread_join(coder->thread, NULL);
	free(coder);
}

void	run_n_coders_test(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		pthread_create(&sim->coders[i].thread, NULL,
			test_cycle, &sim->coders[i]);
		i++;
	}
	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i ++;
	}
}
