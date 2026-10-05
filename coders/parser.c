/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 18:03:54 by nkerstin          #+#    #+#             */
/*   Updated: 2026/10/01 14:37:50 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_int(const char *nb, int *out, const char *name)
{
	long	value;
	int		i;

	if (!nb || !nb[0])
		return (fprintf(stderr, "[ERROR] %s: missing value\n", name), 1);
	value = 0;
	i = 0;
	while (nb[i])
	{
		if (nb[i] < '0' || nb[i] > '9')
			return (fprintf(stderr, "[ERROR] %s: '%s' is not a valid number\n",
					name, nb), 1);
		value = value * 10 + (nb[i] - '0');
		if (value > INT_MAX)
			return (fprintf(stderr,
					"[ERROR] %s: value exceeds INT_MAX\n", name), 1);
		i++;
	}
	if (value == 0 && strcmp(name, "dongle_cooldown") == 0)
		return (*out = (int)value, 0);
	if (value == 0)
		return (fprintf(stderr,
				"[ERROR] %s: must be a positive integer\n", name), 1);
	*out = (int)value;
	return (0);
}

static int	parse_scheduler(const char *arg, t_scheduler *out)
{
	if (!arg)
		return (1);
	if (strcmp(arg, "fifo") == 0)
		return (*out = FIFO, 0);
	if (strcmp(arg, "edf") == 0)
		return (*out = EDF, 0);
	return (fprintf(stderr,
			"[ERROR] Pick a correct scheduler (fifo), (edf)\n"), 1);
}

int	parse(int argc, char **argv, t_params *params)
{
	if (argc != 9)
		return (fprintf(stderr, "[ERROR] Argument count is not 8\n"), 1);
	if (parse_int(argv[1], &params->number_of_coders, "number_of_coders"))
		return (1);
	if (parse_int(argv[2], &params->time_to_burnout, "time_to_burnout"))
		return (1);
	if (parse_int(argv[3], &params->time_to_compile, "time_to_compile"))
		return (1);
	if (parse_int(argv[4], &params->time_to_debug, "time_to_debug"))
		return (1);
	if (parse_int(argv[5], &params->time_to_refactor, "time_to_refactor"))
		return (1);
	if (parse_int(argv[6], &params->number_of_compiles_required,
			"number_of_compiles_required"))
		return (1);
	if (parse_int(argv[7], &params->dongle_cooldown, "dongle_cooldown"))
		return (1);
	return (parse_scheduler(argv[8], &params->scheduler));
}
