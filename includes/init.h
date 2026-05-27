/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 23:50:16 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 19:36:36 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INIT_H
# define INIT_H

# include "data.h"

int			all_numeric(char **args);
int			valid_args(char **args);
int			valid_mode(char *mode);
int			init_simulation(t_sim *simulation, t_args args);
t_coder		*init_coders(t_sim *simulation);
t_dongle	*init_dongles(int n);
t_dongle	*get_right_dongle(int i, t_dongle *dongles);
t_dongle	*get_left_dongle(int i, int n, t_dongle *dongles);
int			create_sim_mutexes(t_sim *simulation);
int			create_coder_mutexes(t_coder *coder, t_sim *sim, int i);

#endif
