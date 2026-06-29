/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_operations.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 11:45:08 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/31 11:45:09 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
After input validation, for each value in the arguments, creates a node of type
t_lst_node, defined in the header file. It initiates all node's members and
calculates ids for the first time. 
*/
void	init_list(t_lst_node **head, int lst_len, char **values)
{
	t_lst_node	*node;
	int			i;

	i = 0;
	while (i < lst_len)
	{
		node = malloc(sizeof(t_lst_node));
		if (!node)
			return ;
		node->value = (int)ft_atol(values[lst_len - i - 1]);
		node->id = lst_len - i - 1;
		node->target = 0;
		node->is_above_med = 0;
		node->push_cost = 0;
		node->prev = NULL;
		node->next = *head;
		if (*head)
			(*head)->prev = node;
		*head = node;
		i++;
	}
	get_aim_ids(head);
}

/*Returns a node with the biggest value. Operates on aim_id instead*/
t_lst_node	*get_min_max(t_lst_node **head, int flag)
{
	t_lst_node	*node;
	t_lst_node	*result;

	node = *head;
	result = node;
	while (node)
	{
		if (flag == 1 && result->value < node->value)
			result = node;
		else if (flag == -1 && result->value > node->value)
			result = node;
		node = node->next;
	}
	return (result);
}

/*Recalculates indexes of nodes. Is used after any changes within the list*/
void	adjust_indexes(t_lst_node **head)
{
	t_lst_node	*node;
	int			i;

	i = 0;
	node = *head;
	while (node)
	{
		node->id = i;
		i++;
		node = node->next;
	}
}

/*
Calculates the aim index for each node. Aim index is a position,
on which current node should be in when the list is sorted
*/
void	get_aim_ids(t_lst_node **head)
{
	t_lst_node	*node;
	t_lst_node	*rerun_node;
	int			aim_id;

	node = *head;
	while (node)
	{
		aim_id = 0;
		rerun_node = *head;
		while (rerun_node)
		{
			if (node->value > rerun_node->value)
				aim_id++;
			rerun_node = rerun_node->next;
		}
		node->aim_id = aim_id;
		node = node->next;
	}
}

/*
Calculates the aim index for each node, however, 
it includes nodes from both stacks. Aim index is a position,
on which current node should be in when the list is sorted.
*/
void	get_global_aim_ids(t_lst_node **head_a, t_lst_node **head_b)
{
	t_lst_node		*node;
	t_lst_node		*rerun_node;
	int				aim_id;

	node = *head_a;
	while (node)
	{
		aim_id = 0;
		rerun_node = *head_a;
		while (rerun_node)
		{
			if (node->value > rerun_node->value)
				aim_id++;
			rerun_node = rerun_node->next;
		}
		rerun_node = *head_b;
		while (rerun_node)
		{
			if (node->value > rerun_node->value)
				aim_id++;
			rerun_node = rerun_node->next;
		}
		node->aim_id = aim_id;
		node = node->next;
	}
}
