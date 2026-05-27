/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 17:07:20 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 21:47:05 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_last_compile(t_coder *coder)
{
	long	time;

	pthread_mutex_lock(&coder->compile_lock);
	time = coder->last_compile_time;
	pthread_mutex_unlock(&coder->compile_lock);
	return (time);
}

void	set_last_compile(t_coder *coder, long time)
{
	pthread_mutex_lock(&coder->compile_lock);
	coder->last_compile_time = time + coder->sim->args.time_to_compile;
	coder->deadline = coder->last_compile_time
		+ coder->sim->args.time_to_burnout;
	pthread_mutex_unlock(&coder->compile_lock);
}

long	get_deadline(t_coder *coder)
{
	long	deadline;

	pthread_mutex_lock(&coder->compile_lock);
	deadline = coder->deadline;
	pthread_mutex_unlock(&coder->compile_lock);
	return (deadline);
}

void	free_queue(t_list **lst)
{
	t_list	*current;
	t_list	*next;

	current = *lst;
	while (current)
	{
		next = current->next;
		free(current);
		current = next;
	}
	*lst = NULL;
}
