/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 11:16:13 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/13 11:41:32 by nkerstin         ###   ########.fr       */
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
		usleep(100);
	}
	return (NULL);
}
