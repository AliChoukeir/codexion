/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 22:21:44 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/27 22:52:14 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/codexion.h"

int	main(int argc, char **argv)
{
	if (argc != 9)
		return (argc_error());
	if (!valid_args(argv))
		return (args_error());
	run_simulation(argv);
	return (0);
}
