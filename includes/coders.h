/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/10 18:46:35 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 19:36:41 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODERS_H
# define CODERS_H

void	release_dongles(t_coder *coder);
void	refactor(t_coder *coder);
void	debug(t_coder *coder);
void	compile(t_coder *coder);
void	take_dongles_fifo(t_coder *coder, t_dongle *first, t_dongle *second);
void	take_dongles_edf(t_coder *coder, t_dongle *first, t_dongle *second);
int		try_to_take(t_coder *coder, t_dongle *first, t_dongle *second);
void	start_compiling(t_dongle *first, t_dongle *second);
void	add_to_queue(t_list **lst, t_coder *coder);
void	remove_from_queue(t_list **lst1, t_list **lst2);
int		compare(t_list **lst, t_list *curr, t_list *prev, t_list *new);
void	add_to_priority_queue(t_list **lst, t_coder *coder);
void	take_dongles(t_coder *coder);

#endif