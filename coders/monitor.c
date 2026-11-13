/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 11:19:08 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/13 11:43:34 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*monitor_cycle(void *arg)
{
	t_simulation	*sim;

	sim = (t_simulation *) arg;
	sleep_ms(sim, 100);
	set_stopped(sim);
	return (NULL);
}
