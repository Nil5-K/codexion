/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:12:43 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 15:37:25 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_params		params;
	t_simulation	*sim;

	if (parse(argc, argv, &params))
		return (1);
	print_args(&params);
	sim = init_sim(&params);
	if (sim)
	{
		run_coders(sim);
		free_sim(sim);
	}
	return (0);
}
