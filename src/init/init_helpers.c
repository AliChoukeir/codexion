/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 19:31:24 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/24 18:53:23 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	create_sim_mutexes(t_sim *simulation)
{
	if (pthread_cond_init(&simulation->stop_cond, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&simulation->sim_lock, NULL) != 0)
	{
		pthread_cond_destroy(&simulation->stop_cond);
		return (0);
	}
	if (pthread_mutex_init(&simulation->log_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&simulation->sim_lock);
		pthread_cond_destroy(&simulation->stop_cond);
		return (0);
	}
	return (1);
}

int	create_coder_mutexes(t_coder *coder, t_sim *sim, int i)
{
	if (pthread_mutex_init(&coder->compile_lock, NULL) != 0)
	{
		while (--i >= 0)
			pthread_mutex_destroy(&coder->compile_lock);
		free(sim->coders);
		return (0);
	}
	return (1);
}
