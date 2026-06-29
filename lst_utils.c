/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 14:54:41 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/31 14:54:42 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*Calculates and returns linked list length*/
int	lstlen(t_lst_node **head)
{
	t_lst_node	*node;
	int			i;

	i = 0;
	node = *head;
	while (node)
	{
		i++;
		node = node->next;
	}
	return (i);
}

/*Frees all nodes on a list*/
void	free_list(t_lst_node **head)
{
	t_lst_node	*node;
	t_lst_node	*temp;

	node = *head;
	while (node)
	{
		temp = node->next;
		free(node);
		node = temp;
	}
	*head = NULL;
}

/*
Used for optimal sorting of four numbers. It extracts values into an array.
It is used for simulating operations without actually doing them. 
*/
int	*get_array_from_lst(t_lst_node **head)
{
	t_lst_node	*node;
	int			*array;
	int			i;

	node = *head;
	array = malloc(4 * sizeof(int));
	i = 0;
	while (node)
	{
		array[i] = node->aim_id;
		node = node->next;
		i++;
	}
	return (array);
}
