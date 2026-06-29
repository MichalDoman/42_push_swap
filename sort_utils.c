/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:36:05 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/10 13:36:08 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Based on node's index and the length of the lists, calulates
whether the node is above median. It is used to determine if
it is cheaper to rotate or reverse rotate.
*/
void	compare_to_median(t_lst_node **head_a, t_lst_node **head_b)
{
	t_lst_node	*node;
	int			lst_len;

	node = *head_a;
	lst_len = lstlen(head_a);
	while (node)
	{
		node->is_above_med = 0;
		if (node->id > lst_len / 2)
			node->is_above_med = 1;
		node = node->next;
	}
	node = *head_b;
	lst_len = lstlen(head_b);
	while (node)
	{
		node->is_above_med = 0;
		if (node->id > lst_len / 2)
			node->is_above_med = 1;
		node = node->next;
	}
}

/*
Finds a node with the lowest push_cost in a stack.
*/
t_lst_node	*find_cheapest(t_lst_node **head)
{
	t_lst_node	*cur_node;
	t_lst_node	*cheapest;

	cur_node = *head;
	cheapest = cur_node;
	while (cur_node)
	{
		if (cur_node->push_cost == 0)
			return (cur_node);
		if (cur_node->push_cost < cheapest->push_cost)
			cheapest = cur_node;
		cur_node = cur_node->next;
	}
	return (cheapest);
}

/*
Takes a pointer to first node on the list.
Checks if the stack is sorted.
*/
int	is_sorted(t_lst_node **head)
{
	t_lst_node	*node;

	node = *head;
	while (node->next)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}

/*
Based on the target's id it finds the target node in a given
stack, and returns it.
*/
t_lst_node	*get_target_node(t_lst_node **head, int target_id)
{
	t_lst_node	*target;

	target = *head;
	while (target->aim_id != target_id)
		target = target->next;
	return (target);
}

/*
Checks if the node is above the median and rotates or
reverse rotates until it is at the top of the stack.
*/
void	get_node_to_top(t_lst_node **head, t_lst_node *node, char c)
{
	while (*head != node)
	{
		if (node->is_above_med)
			rotate_rev(head, c);
		else
			rotate(head, c);
	}
}
