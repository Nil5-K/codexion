/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 17:22:26 by nkerstin          #+#    #+#             */
/*   Updated: 2026/11/10 09:11:23 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_params		params;
	t_simulation	sim;
	
	if (parse(argc, argv, &params))
		return (1);
	init_sim(&sim, &params);
	free_sim(&sim);
}
