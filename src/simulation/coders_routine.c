/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders_routine.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 23:12:26 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 22:04:45 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coders_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->sim->args.number_of_coders == 1)
	{
		precise_sleep(coder->sim->args.time_to_burnout, coder->sim);
		log_state(coder, "burned out");
		set_stop(coder->sim);
		return (NULL);
	}
	while (!sim_stopped(coder->sim))
	{
		take_dongles(coder);
		if (sim_stopped(coder->sim))
		{
			release_dongles(coder);
			break ;
		}
		compile(coder);
		release_dongles(coder);
		debug(coder);
		refactor(coder);
	}
	return (NULL);
}
