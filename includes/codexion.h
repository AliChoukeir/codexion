/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 22:21:57 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/02 23:20:23 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "data.h"
# include "helpers.h"
# include "init.h"
# include "monitor.h"
# include "coders.h"
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <string.h>

int		not_positive(char **args);
void	run_simulation(char **argv);
void	start_sim(t_sim *sim);
void	*coders_routine(void *arg);
void	*monitor_routine(void *arg);

#endif