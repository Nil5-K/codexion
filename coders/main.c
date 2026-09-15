/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:12:43 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/15 17:54:14 by nkerstin         ###   ########.fr       */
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
		run_n_coders_test(sim);
		free_sim(sim);
	}
	return (0);
}
