/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 19:21:50 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 19:22:54 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

long	timestamp_ms(t_sim *sim)
{
	return (current_time_ms() - sim->start_time);
}

static void	timed_chunk_wait(t_sim *sim, long chunk_ms)
{
	struct timespec	ts;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	ts.tv_sec = tv.tv_sec + (chunk_ms / 1000);
	ts.tv_nsec = (tv.tv_usec * 1000) + ((chunk_ms % 1000) * 1000000);
	if (ts.tv_nsec >= 1000000000)
	{
		ts.tv_sec++;
		ts.tv_nsec -= 1000000000;
	}
	pthread_mutex_lock(&sim->sim_lock);
	pthread_cond_timedwait(&sim->stop_cond, &sim->sim_lock, &ts);
	pthread_mutex_unlock(&sim->sim_lock);
}

void	precise_sleep(long duration_ms, t_sim *sim)
{
	long	deadline;
	long	remaining;

	deadline = current_time_ms() + duration_ms;
	while (1)
	{
		if (sim_stopped(sim))
			return ;
		remaining = deadline - current_time_ms();
		if (remaining <= 0)
			return ;
		if (remaining >= 1)
			remaining = 1;
		timed_chunk_wait(sim, remaining);
	}
}
