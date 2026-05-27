/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 17:20:29 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 20:25:32 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	check_burnout(t_sim *sim)
{
	int		i;
	t_coder	*coder;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		coder = &sim->coders[i];
		if (current_time_ms()
			- get_last_compile(coder) >= sim->args.time_to_burnout)
		{
			pthread_mutex_lock(&sim->log_lock);
			printf("%ld %d burned out\n", timestamp_ms(sim), coder->id);
			pthread_mutex_unlock(&sim->log_lock);
			set_stop(sim);
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_nb_compile(t_sim *sim)
{
	int		i;
	t_coder	*coder;

	i = 0;
	while (i < sim->args.number_of_coders)
	{
		coder = &sim->coders[i];
		pthread_mutex_lock(&coder->compile_lock);
		if (coder->compiles_done < sim->args.number_of_compiles_required)
		{
			pthread_mutex_unlock(&coder->compile_lock);
			return (0);
		}
		pthread_mutex_unlock(&coder->compile_lock);
		i++;
	}
	pthread_mutex_lock(&sim->log_lock);
	printf("All coders completed their compilation!\n");
	pthread_mutex_unlock(&sim->log_lock);
	set_stop(sim);
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!sim_stopped(sim))
	{
		if (check_burnout(sim))
			return (NULL);
		if (check_nb_compile(sim))
			return (NULL);
		precise_sleep(5, sim);
	}
	return (NULL);
}
