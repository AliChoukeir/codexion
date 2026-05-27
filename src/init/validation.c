/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 22:34:17 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 21:56:02 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	all_numeric(char **args)
{
	int	i;
	int	j;

	i = 1;
	while (args[i] && i < 8)
	{
		j = 0;
		while (args[i][j])
		{
			if (!is_numeric(args[i][j]))
			{
				printf("%s has a non-numeric character!\n", args[i]);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	valid_mode(char *mode)
{
	if (!strcmp(mode, "fifo"))
		return (1);
	else if (!strcmp(mode, "edf"))
		return (1);
	printf("%s is not an option(fifo or edf)\n", mode);
	return (0);
}

int	not_positive(char **args)
{
	int	i;
	int	num;

	i = 1;
	if (atoi(args[2]) <= 0 || atoi(args[1]) <= 0)
		return (0);
	while (i < 8)
	{
		num = atoi(args[i]);
		if (num < 0)
		{
			printf("%d must be positive\n", num);
			return (0);
		}
		i++;
	}
	return (1);
}

int	valid_args(char **args)
{
	if (!not_positive(args))
		return (0);
	if (!all_numeric(args))
		return (0);
	if (!valid_mode(args[8]))
		return (0);
	return (1);
}
