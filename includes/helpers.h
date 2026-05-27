/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 23:32:03 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 21:52:40 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HELPERS_H
# define HELPERS_H

int		is_numeric(char c);
int		args_error(void);
int		argc_error(void);
long	current_time_ms(void);
long	timestamp_ms(t_sim *sim);
void	precise_sleep(long duration_ms, t_sim *sim);
int		sim_stopped(t_sim *sim);
void	set_stop(t_sim *sim);
void	log_state(t_coder *coder, char *state);
void	free_queue(t_list **lst);

#endif