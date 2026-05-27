/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders_helper.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 23:45:19 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/21 17:05:43 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_dongle	*get_right_dongle(int i, t_dongle *dongles)
{
	return (&dongles[i]);
}

t_dongle	*get_left_dongle(int i, int n, t_dongle *dongles)
{
	if (i == n - 1)
		return (&dongles[0]);
	return (&dongles[i + 1]);
}

void	release_dongles(t_coder *coder)
{
	int	cooldown;

	cooldown = coder->sim->args.dongle_cooldown;
	pthread_mutex_lock(&coder->left_dongle->dongle_lock);
	coder->left_dongle->is_available = 1;
	coder->left_dongle->cooldown = current_time_ms() + cooldown;
	coder->left_dongle->last_release_time = current_time_ms();
	pthread_mutex_unlock(&coder->left_dongle->dongle_lock);
	pthread_mutex_lock(&coder->right_dongle->dongle_lock);
	coder->right_dongle->is_available = 1;
	coder->right_dongle->cooldown = current_time_ms() + cooldown;
	coder->right_dongle->last_release_time = current_time_ms();
	pthread_mutex_unlock(&coder->right_dongle->dongle_lock);
}

void	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	if (coder->id % 2)
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	else
	{
		second = coder->right_dongle;
		first = coder->left_dongle;
	}
	if (sim_stopped(coder->sim))
		return ;
	if (coder->sim->args.scheduler == FIFO)
		take_dongles_fifo(coder, first, second);
	else
		take_dongles_edf(coder, first, second);
	log_state(coder, "has taken a dongle");
	log_state(coder, "has taken a dongle");
	set_last_compile(coder, current_time_ms());
}
