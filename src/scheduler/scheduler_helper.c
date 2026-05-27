/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 21:34:32 by achoukei          #+#    #+#             */
/*   Updated: 2026/05/22 21:36:22 by achoukei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	add_to_queue(t_list **lst, t_coder *coder)
{
	t_list	*new;
	t_list	*curr;

	new = (t_list *)malloc(sizeof(t_list));
	if (!new)
		return ;
	new->coder = coder;
	new->deadline = get_deadline(coder);
	new->next = NULL;
	if (!lst || !*lst)
	{
		*lst = new;
		return ;
	}
	curr = *lst;
	while (curr->next)
		curr = curr->next;
	curr->next = new;
}

void	remove_from_queue(t_list **lst1, t_list **lst2)
{
	t_list	*head1;
	t_list	*next1;
	t_list	*head2;
	t_list	*next2;

	if (!lst1 || !*lst1 || !lst2 || !*lst2)
		return ;
	head1 = *lst1;
	next1 = head1->next;
	free(head1);
	*lst1 = next1;
	head2 = *lst2;
	next2 = head2->next;
	free(head2);
	*lst2 = next2;
}

int	compare(t_list **lst, t_list *curr, t_list *prev, t_list *new)
{
	if (new->deadline <= curr->deadline)
	{
		if (!prev)
		{
			*lst = new;
			new->next = curr;
			return (1);
		}
		prev->next = new;
		new->next = curr;
		return (1);
	}
	return (0);
}

void	add_to_priority_queue(t_list **lst, t_coder *coder)
{
	t_list	*new;
	t_list	*current;
	t_list	*previous;

	new = (t_list *)malloc(sizeof(t_list));
	if (!new || !lst)
		return ;
	new->coder = coder;
	new->deadline = get_deadline(coder);
	new->next = NULL;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	current = *lst;
	previous = NULL;
	while (current)
	{
		if (compare(lst, current, previous, new))
			return ;
		previous = current;
		current = current->next;
	}
	previous->next = new;
}
