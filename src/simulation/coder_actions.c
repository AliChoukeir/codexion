/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 18:18:59 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 20:14:51 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile(t_coder *coder)
{
	log_state(coder, "is compiling");
	pthread_mutex_lock(&coder->compile_lock);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->compile_lock);
	precise_sleep(coder->sim->args.time_to_compile, coder->sim);
}

void	debug(t_coder *coder)
{
	log_state(coder, "is debugging");
	precise_sleep(coder->sim->args.time_to_debug, coder->sim);
}

void	refactor(t_coder *coder)
{
	log_state(coder, "is refactoring");
	precise_sleep(coder->sim->args.time_to_refactor, coder->sim);
}
