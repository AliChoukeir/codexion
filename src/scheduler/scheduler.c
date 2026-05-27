/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:04:07 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 19:18:17 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	take_dongles_fifo(t_coder *coder, t_dongle *first, t_dongle *second)
{
	pthread_mutex_lock(&first->dongle_lock);
	add_to_queue(&first->queue, coder);
	pthread_mutex_unlock(&first->dongle_lock);
	pthread_mutex_lock(&second->dongle_lock);
	add_to_queue(&second->queue, coder);
	pthread_mutex_unlock(&second->dongle_lock);
	if (sim_stopped(coder->sim))
		return ;
	try_to_take(coder, first, second);
}

void	take_dongles_edf(t_coder *coder, t_dongle *first, t_dongle *second)
{
	pthread_mutex_lock(&first->dongle_lock);
	add_to_priority_queue(&first->queue, coder);
	pthread_mutex_unlock(&first->dongle_lock);
	pthread_mutex_lock(&second->dongle_lock);
	add_to_priority_queue(&second->queue, coder);
	pthread_mutex_unlock(&second->dongle_lock);
	if (sim_stopped(coder->sim))
		return ;
	try_to_take(coder, first, second);
}

int	try_to_take(t_coder *coder, t_dongle *first, t_dongle *second)
{
	int	now;
	int	at_front;

	while (1)
	{
		if (sim_stopped(coder->sim))
			return (0);
		pthread_mutex_lock(&first->dongle_lock);
		pthread_mutex_lock(&second->dongle_lock);
		now = current_time_ms();
		at_front = ((first->queue->coder == coder)
				&& (second->queue->coder == coder));
		if ((now >= first->cooldown) && (first->is_available)
			&& (now >= second->cooldown) && (second->is_available) && at_front)
		{
			start_compiling(first, second);
			return (1);
		}
		pthread_mutex_unlock(&first->dongle_lock);
		pthread_mutex_unlock(&second->dongle_lock);
		precise_sleep(5, coder->sim);
	}
	return (0);
}

void	start_compiling(t_dongle *first, t_dongle *second)
{
	first->is_available = 0;
	second->is_available = 0;
	remove_from_queue(&first->queue, &second->queue);
	pthread_mutex_unlock(&first->dongle_lock);
	pthread_mutex_unlock(&second->dongle_lock);
}
