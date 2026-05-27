/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 17:21:06 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 18:49:14 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MONITOR_H
# define MONITOR_H

long	get_last_compile(t_coder *coder);
void	set_last_compile(t_coder *coder, long time);
int		check_burnout(t_sim *sim);
long	get_deadline(t_coder *coder);

#endif