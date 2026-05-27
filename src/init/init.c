/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 23:17:54 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 21:35:50 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_dongle	*init_dongles(int n)
{
	t_dongle	*dongles;
	int			i;

	dongles = (t_dongle *)malloc(sizeof(t_dongle) * n);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < n)
	{
		if (pthread_mutex_init(&dongles[i].dongle_lock, NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&dongles[i].dongle_lock);
			free(dongles);
			return (NULL);
		}
		dongles[i].queue = NULL;
		dongles[i].last_release_time = 0;
		dongles[i].is_available = 1;
		dongles[i].cooldown = current_time_ms();
		i++;
	}
	return (dongles);
}

t_coder	*init_coders(t_sim *simulation)
{
	t_coder	*coders;
	int		n;
	int		i;

	n = simulation->args.number_of_coders;
	coders = (t_coder *)malloc(sizeof(t_coder) * n);
	if (!coders)
		return (NULL);
	i = 0;
	while (i < n)
	{
		coders[i].id = i + 1;
		coders[i].last_compile_time = simulation->start_time;
		coders[i].compiles_done = 0;
		coders[i].deadline = simulation->args.dongle_cooldown;
		coders[i].left_dongle = get_left_dongle(i, n, simulation->dongles);
		coders[i].right_dongle = get_right_dongle(i, simulation->dongles);
		if (!create_coder_mutexes(&coders[i], simulation, i))
			return (NULL);
		coders[i].sim = simulation;
		i++;
	}
	return (coders);
}

void	cleanup_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].dongle_lock);
		i++;
	}
	pthread_mutex_destroy(&sim->sim_lock);
	pthread_mutex_destroy(&sim->log_lock);
	if (sim->dongles)
		free(sim->dongles);
}

int	init_simulation(t_sim *simulation, t_args args)
{
	simulation->args = args;
	simulation->start_time = current_time_ms();
	simulation->stop = 0;
	simulation->dongles = NULL;
	simulation->coders = NULL;
	if (!create_sim_mutexes(simulation))
		return (0);
	simulation->finished_coders = 0;
	simulation->dongles = init_dongles(args.number_of_coders);
	if (!simulation->dongles)
	{
		pthread_mutex_destroy(&simulation->sim_lock);
		pthread_mutex_destroy(&simulation->log_lock);
		return (0);
	}
	simulation->coders = init_coders(simulation);
	if (!simulation->coders)
	{
		cleanup_dongles(simulation);
		return (0);
	}
	return (1);
}
