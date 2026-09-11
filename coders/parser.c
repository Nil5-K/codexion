/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:03:54 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/11 21:13:35 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_int(char *nb, int	*out)
{
	int	i;

	i = 0;
	if (!nb || !nb[0])
		return (1);
	while (nb[i])
	{
		if (nb[i] < '0' || nb[i] > '9')
			return (fprintf(stderr,
					"[ERROR] Input is not a Number or negative\n"), 1);
		i ++;
	}
	*out = atoi(nb);
	if (*out <= 0)
		return (fprintf(stderr, "[ERROR] Input exceeds INT_MIN, INT_MAX\n"), 1);
	return (0);
}

static int	parse_scheduler(const char *arg, t_scheduler out)
{
	if (!arg)
		return (1);
	if (strcmp(arg, "fifo") == 0)
		return (out = FIFO, 0);
	if (strcmp(arg, "edf") == 0)
		return (out = EDF, 0);
	return (fprintf(stderr,
			"[ERROR] Pick a correct scheduler (fifo), (edf)\n"), 1);
}

int	parse(int argc, char **argv, t_params *params)
{
	int		arg_array[7];
	int		i;

	i = 0;
	arg_array[0] = params->number_of_coders;
	arg_array[1] = params->time_to_burnout;
	arg_array[2] = params->time_to_compile;
	arg_array[3] = params->time_to_debug;
	arg_array[4] = params->time_to_refactor;
	arg_array[5] = params->number_of_compiles_required;
	arg_array[6] = params->dongle_cooldown;
	if (argc != 9)
		return (fprintf(stderr, "[ERROR] Argument count is not 8\n"), 1);
	while (i < 7)
	{
		if (parse_int(argv[i + 1], &arg_array[i]))
			return (1);
		i ++;
	}
	return (parse_scheduler(argv[8], params->scheduler));
}
