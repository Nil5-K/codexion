/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 22:31:15 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/10 00:23:50 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	get_time_ms(void)
{
	struct timeval	tv;
	long long		ms;

	gettimeofday(&tv, NULL);
	ms = (long long) tv.tv_sec * 1000 + tv.tv_usec / 1000;
	return (ms);
}

long long	elapsed_time(t_simulation *sim)
{
	return (get_time_ms() - sim->start_time);
}

int	sleep_ms(t_simulation *sim, long long ms)
{
	long long	target;
	long long	remaining;
	int			sleep_step;

	target = get_time_ms() + ms;
	sleep_step = 500;
	while (get_time_ms() < target)
	{
		if (is_stopped(sim))
			return (1);
		remaining = (target - get_time_ms()) * 1000;
		if (remaining > sleep_step)
			remaining = sleep_step;
		if (remaining > 0)
			usleep(remaining);
	}
	return (0);
}
