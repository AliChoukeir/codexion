/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 23:01:28 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 19:20:49 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	argc_error(void)
{
	fprintf(stderr,
		"You must enter all the required arguments!\n"
		"number_of_coders time_to_burnout"
		" time_to_compile time_to_debug"
		" time_to_refactor number_of_compiles_required "
		"dongle_cooldown scheduler\n");
	return (2);
}

int	args_error(void)
{
	printf("All arguments must be valid!\n");
	return (1);
}
