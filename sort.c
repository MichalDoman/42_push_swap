/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 13:35:57 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/10 13:35:59 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Finds a target from stack B, for each node in stack A.
The target is a number that is the closest smaller.
If node A is the smallest, biggest number from B will be the target.
*/
void	get_targets(t_lst_node **head_a, t_lst_node **head_b)
{
	t_lst_node	*a_node;
	t_lst_node	*b_node;
	int			diff;

	a_node = *head_a;
	while (a_node)
	{
		b_node = *head_b;
		diff = -1;
		while (b_node)
		{
			if (a_node->aim_id > b_node->aim_id)
			{
				if (diff < 0 || (a_node->aim_id - b_node->aim_id) < diff)
				{
					diff = a_node->aim_id - b_node->aim_id;
					a_node->target = b_node->aim_id;
				}
			}
			if (diff < 0)
				a_node->target = (get_min_max(head_b, 1))->aim_id;
			b_node = b_node->next;
		}
		a_node = a_node->next;
	}
}

/*
Finds a target from stack A, for each node in stack B.
The target is a number that is the closest bigger.
If node B is the biggest, smallest number from A will be the target.
It is ther reverse of get_targets.
*/
void	get_targets_back(t_lst_node **head_a, t_lst_node **head_b)
{
	t_lst_node	*a_node;
	t_lst_node	*b_node;
	int			diff;

	b_node = *head_b;
	while (b_node)
	{
		a_node = *head_a;
		diff = -1;
		while (a_node)
		{
			if (a_node->aim_id > b_node->aim_id)
			{
				if (diff < 0 || (a_node->aim_id - b_node->aim_id) < diff)
				{
					diff = a_node->aim_id - b_node->aim_id;
					b_node->target = a_node->aim_id;
				}
			}
			if (diff < 0)
				b_node->target = (get_min_max(head_a, -1))->aim_id;
			a_node = a_node->next;
		}
		b_node = b_node->next;
	}
}

/*
Calculates how many operation it would take to move a node from
stack A, along with its target from stack B, to the tops of the
lists. If both should move the same direction uses rr and rrr.
*/
void	calc_push_costs(t_lst_node **head_a, t_lst_node **head_b)
{
	t_lst_node	*a_node;
	t_lst_node	*b_node;
	int			a_cost;
	int			b_cost;

	a_node = *head_a;
	while (a_node)
	{
		a_cost = a_node->id;
		if (a_node->is_above_med)
			a_cost = lstlen(head_a) - a_node->id;
		b_node = get_target_node(head_b, a_node->target);
		b_cost = b_node->id;
		if (b_node->is_above_med)
			b_cost = lstlen(head_b) - b_node->id;
		if (a_node->is_above_med == b_node->is_above_med)
		{
			a_node->push_cost = b_cost;
			if (a_cost > b_cost)
				a_node->push_cost = a_cost;
		}
		else
			a_node->push_cost = a_cost + b_cost;
		a_node = a_node->next;
	}
}

/*
Aligns the cheapest node from stack A with its target in
stack B. Then pushes it to stack B.
*/
void	push_a_to_b(t_lst_node **a, t_lst_node **b, t_lst_node *node)
{
	t_lst_node	*t;

	t = get_target_node(b, node->target);
	while (node != *a && t != *b && node->is_above_med == t->is_above_med)
	{
		if (node->is_above_med)
			apply_both(a, b, 'R');
		else
			apply_both(a, b, 'r');
	}
	get_node_to_top(a, node, 'a');
	get_node_to_top(b, t, 'b');
	push(b, a, 'b');
}

/*
Aligns current node from stack B, with its target in stack A.
Then pushes it to stack A.
*/
void	push_b_to_a(t_lst_node **a, t_lst_node **b, t_lst_node *node)
{
	t_lst_node	*t;

	t = get_target_node(a, node->target);
	while (node != *b && t != *a && node->is_above_med == t->is_above_med)
	{
		if (node->is_above_med)
			apply_both(a, b, 'R');
		else
			apply_both(a, b, 'r');
	}
	get_node_to_top(b, node, 'b');
	get_node_to_top(a, t, 'a');
	push(a, b, 'a');
}
