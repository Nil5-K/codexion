/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_benchmark.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:10:59 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/12 03:32:44 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_args(t_params *params)
{
	printf("Number of Coders: %d\n", params->number_of_coders);
	printf("Burnout Time: %dms\n", params->time_to_burnout);
	printf("Compile Time: %dms\n", params->time_to_compile);
	printf("Debug Time: %dms\n", params->time_to_debug);
	printf("Refactor Time: %dms\n", params->time_to_refactor);
	printf("Compiles ges.: %d\n", params->number_of_compiles_required);
	printf("Donglecooldown Time: %dms\n", params->dongle_cooldown);
	printf("Scheduler: %d\n", params->scheduler);
}
