/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 17:22:26 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/13 11:41:05 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_params		params;
	t_simulation	sim;

	if (parse(argc, argv, &params))
		return (1);
	if (init_sim(&sim, &params))
		return (1);
	if (start_sim(&sim))
		return (free_sim(&sim), 1);
	join_sim(&sim);
	free_sim(&sim);
	return (0);
}
