/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:12:34 by nkerstin          #+#    #+#             */
/*   Updated: 2026/09/17 19:41:49 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef enum e_state
{
	COMPILING,
	DEBUGGING,
	REFACTORING,
	BURNED_OUT
}	t_state;

typedef struct s_params
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	t_scheduler	scheduler;
}	t_params;

typedef struct s_simulation	t_simulation;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				is_available;
	long			last_release_time;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	t_dongle		*left;
	t_dongle		*right;
	int				current_compile_count;
	long long		last_compile_start;
	t_state			state;
	t_simulation	*sim;
}	t_coder;

struct s_simulation
{
	t_params		params;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	log_mutex;
	pthread_t		monitor_thread;
	long long		start_time;
	int				is_running;
};

// Parser
int				parse(int argc, char **argv, t_params *params);

// FIXME: Bullshii
void			print_args(t_params *params);

// Simulation
t_simulation	*init_sim(t_params *params);
void			free_sim(t_simulation *sim);

// Time
long long		get_current_time_ms(void);

// Logger
void			log_has_message(t_coder *coder);
void			log_is_message(t_coder *coder);
void			log_burned_out_message(t_coder *coder);

// Coder
void			run_coders(t_simulation *sim);

// Dongle
void			init_dongles(t_simulation *sim);
void			destroy_dongles(t_simulation *sim);
void			acquire_dongles(t_coder *coder);

// Monitor
void			*monitor_cycle(void *data);

// Tests (no dongle)
void			run_one_coder_test(t_simulation *sim);
void			run_n_coders_test(t_simulation *sim);
