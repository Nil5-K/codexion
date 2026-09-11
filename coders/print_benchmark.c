/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_benchmark.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:10:59 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/11 21:13:37 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_args(t_params *params)
{
	printf("Coders: %d\n", params->number_of_coders);
	printf("Burnouttime: %dms\n", params->time_to_burnout);
	printf("Compiletime: %dms\n", params->time_to_compile);
	printf("Debugtime: %dms\n", params->time_to_debug);
	printf("Refactortime: %dms\n", params->time_to_refactor);
	printf("Compiles ges.: %d\n", params->number_of_compiles_required);
	printf("Donglecooldowntime: %dms\n", params->dongle_cooldown);
	printf("Scheduler: %d\n", params->scheduler);
}
