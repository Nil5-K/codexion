/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 14:02:00 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/14 21:10:53 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	get_current_time_ms(void)
{
	struct timeval	tv;
	long long		ms;

	gettimeofday(&tv, NULL);
	ms = (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000;
	return (ms);
}

static long long	elapsed_ms(t_coder *coder)
{
	return (get_current_time_ms() - coder->sim->start_time);
}

void	log_has_message(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->log_mutex);
	printf("%lld %d has taken a dongle\n", elapsed_ms(coder), coder->id);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}

void	log_burned_out_message(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->log_mutex);
	printf("%lld %d burned out\n", elapsed_ms(coder), coder->id);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}

void	log_is_message(t_coder *coder)
{
	char	*state;

	pthread_mutex_lock(&coder->sim->log_mutex);
	if (coder->state == COMPILING)
		state = "compiling";
	else if (coder->state == DEBUGGING)
		state = "debugging";
	else if (coder->state == REFACTORING)
		state = "refactoring";
	else
	{
		pthread_mutex_unlock(&coder->sim->log_mutex);
		return ;
	}
	printf("%lld %d is %s\n", elapsed_ms(coder), coder->id, state);
	pthread_mutex_unlock(&coder->sim->log_mutex);
}
