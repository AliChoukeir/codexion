/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 19:22:22 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/24 18:52:52 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_args	*create_args(char **argv)
{
	t_args	*args;

	args = malloc(sizeof(t_args));
	args->number_of_coders = atoi(argv[1]);
	args->time_to_burnout = atoi(argv[2]);
	args->time_to_compile = atoi(argv[3]);
	args->time_to_debug = atoi(argv[4]);
	args->time_to_refactor = atoi(argv[5]);
	args->number_of_compiles_required = atoi(argv[6]);
	args->dongle_cooldown = atoi(argv[7]);
	if (!strcmp(argv[8], "fifo") || !strcmp(argv[8], "FIFO"))
		args->scheduler = FIFO;
	else if (!strcmp(argv[8], "edf") || !strcmp(argv[8], "EDF"))
		args->scheduler = EDF;
	return (args);
}

void	start_sim(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_create(&sim->coders[i].thread, NULL, coders_routine,
			&sim->coders[i]);
		i++;
	}
	pthread_create(&sim->monitor, NULL, monitor_routine, sim);
}

void	wait_simulation(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(sim->monitor, NULL);
}

void	destroy_simulation(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		pthread_mutex_destroy(&sim->coders[i].compile_lock);
		free_queue(&sim->dongles[i].queue);
		pthread_mutex_destroy(&sim->dongles[i].dongle_lock);
		i++;
	}
	pthread_mutex_destroy(&sim->sim_lock);
	pthread_mutex_destroy(&sim->log_lock);
	pthread_cond_destroy(&sim->stop_cond);
	if (sim->dongles)
		free(sim->dongles);
	if (sim->coders)
		free(sim->coders);
	free(sim);
}

void	run_simulation(char **argv)
{
	t_args	*args;
	t_sim	*simulation;

	args = create_args(argv);
	simulation = (t_sim *)malloc(sizeof(t_sim));
	if (!init_simulation(simulation, *args))
		return ;
	start_sim(simulation);
	wait_simulation(simulation);
	destroy_simulation(simulation);
	free(args);
}
