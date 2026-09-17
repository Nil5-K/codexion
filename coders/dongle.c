/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 16:25:59 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 15:49:09 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].is_available = 1;
		sim->dongles[i].last_release_time = 0;
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		i ++;
	}
}

void	destroy_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->params.number_of_coders)
	{
		pthread_cond_destroy(&sim->dongles[i].cond);
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		i ++;
	}
}

void	acquire_dongles(t_coder *coder)
{
	if (coder->id == coder->sim->params.number_of_coders)
	{
		pthread_mutex_lock(&coder->right->mutex);
		log_has_message(coder);
		pthread_mutex_lock(&coder->left->mutex);
		log_has_message(coder);
	}
	else
	{
		pthread_mutex_lock(&coder->left->mutex);
		log_has_message(coder);
		pthread_mutex_lock(&coder->right->mutex);
		log_has_message(coder);
	}
}
