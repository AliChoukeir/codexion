/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 19:28:43 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/24 18:52:47 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DATA_H
# define DATA_H

# include <pthread.h>

typedef enum s_mode
{
	FIFO,
	EDF
}					t_mode;

typedef struct s_args
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	t_mode			scheduler;
}					t_args;

typedef struct s_waiter
{
	struct s_coder	*coder;
	long			priority;
}					t_waiter;

typedef struct s_list
{
	struct s_coder	*coder;
	long			deadline;
	struct s_list	*next;
}					t_list;

typedef struct s_dongle
{
	pthread_mutex_t	dongle_lock;
	long			last_release_time;
	t_list			*queue;
	int				is_available;
	int				cooldown;
}					t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	long			last_compile_time;
	long			deadline;
	pthread_mutex_t	compile_lock;
	int				compiles_done;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	struct s_sim	*sim;
}					t_coder;

typedef struct s_sim
{
	t_args			args;
	long			start_time;
	int				stop;
	int				finished_coders;
	pthread_mutex_t	sim_lock;
	pthread_cond_t	stop_cond;
	pthread_mutex_t	log_lock;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor;
}					t_sim;

#endif