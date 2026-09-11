/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:12:43 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/12 01:38:03 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_simulation	*init_sim(t_params *params)
{
	t_simulation	*sim;

	sim = malloc(sizeof(t_simulation));
	if (!sim)
		return (NULL);
	sim->coders = malloc(sizeof(t_coder) * params->number_of_coders);
	sim->dongles = malloc(sizeof(t_dongle) * params->number_of_coders);
	if (!sim->coders || !sim->dongles)
	{
		free_sim(sim);
		return (NULL);
	}
	return (sim);
}

void	free_sim(t_simulation *sim)
{
	if (sim)
	{
		if (sim->coders || sim->dongles)
		{
			free(sim->coders);
			free(sim->dongles);
		}
		free(sim);
	}
}

int	main(int argc, char **argv)
{
	t_params		params;
	t_simulation	*sim;

	if (!parse(argc, argv, &params))
		print_args(&params);
	sim = init_sim(&params);
	if (sim)
	{
		printf("%p\n\n", sim);
		free(sim);
	}
	return (0);
}
