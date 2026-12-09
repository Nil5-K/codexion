/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:12:34 by nkerstin          #+#    #+#             */
/*   Updated: 2026/12/09 16:29:37 by nkerstin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <pthread.h>
# include <unistd.h>
# include <sys/time.h>

# define LOG_HAS "has taken a dongle"
# define LOG_COMPILING "is compiling"
# define LOG_DEBUGGING "is debugging"
# define LOG_REFACTORING "is refactoring"

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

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

typedef struct s_request
{
	int			coder_id;
	long long	key;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			cap;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	long long		available_at;
	int				in_use;
	t_heap			heap;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	t_simulation	*sim;
	t_dongle		*left;
	t_dongle		*right;
	long long		last_compile_start;
	int				compiles_done;
	pthread_mutex_t	mutex;
	pthread_t		thread;
}	t_coder;

typedef struct s_simulation
{
	long long		start_time;
	int				stopped;
	pthread_mutex_t	log_mutex;
	t_params		*params;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_mutex_t	ticket_mutex;
	int				ticket_counter;
	pthread_t		monitor;
}	t_simulation;

// parser
int			parse(int argc, char **argv, t_params *params);

// time
long long	get_time_ms(void);
long long	elapsed_time(t_simulation *sim);
int			sleep_ms(t_simulation *sim, long long ms);

// logger
void		log_state(t_coder *coder, const char *msg);
void		log_burnout_msg(t_coder *coder);
int			is_stopped(t_simulation *sim);
void		set_stopped(t_simulation *sim);

// heap_utils
int			heap_init(t_heap *heap, int cap);
int			heap_less(t_request *a, t_request *b);
void		heap_swap(t_request *a, t_request *b);
void		heap_free(t_heap *heap);

// heap
int			heap_push(t_heap *heap, t_request req);
t_request	*heap_peek(t_heap *heap);
int			heap_pop(t_heap *heap);

// simulation
int			init_sim(t_simulation *sim, t_params *params);
void		free_sim(t_simulation *sim);
int			start_sim(t_simulation *sim);
void		join_sim(t_simulation *sim);

// coder_utils
void		destroy_coders(t_simulation *sim, int count);
int			init_coders(t_simulation *sim);
long long	first_ticket(t_coder *coder);

// dongle_utils
void		destroy_dongles(t_simulation *sim, int count);
int			init_dongles(t_simulation *sim);
void		lock_pair(t_coder *coder);
void		unlock_pair(t_coder *coder);
void		release_dongle(t_coder *coder);

// coder
void		join_coders(t_simulation *sim, int count);
void		*coder_cycle(void *arg);

// dongle
int			take_dongle(t_coder *coder);

// monitor
void		*monitor_cycle(void *arg);

#endif