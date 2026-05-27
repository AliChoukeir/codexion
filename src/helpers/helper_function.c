/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_function.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 23:27:45 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 19:22:48 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_numeric(char c)
{
	return (c >= '0' && c <= '9');
}

int	sim_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->sim_lock);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->sim_lock);
	return (stopped);
}

void	set_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->sim_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->sim_lock);
}

void	log_state(t_coder *coder, char *state)
{
	pthread_mutex_lock(&coder->sim->log_lock);
	if (!sim_stopped(coder->sim))
		printf("%ld %d %s\n", timestamp_ms(coder->sim), coder->id, state);
	pthread_mutex_unlock(&coder->sim->log_lock);
}
