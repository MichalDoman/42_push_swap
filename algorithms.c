/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 12:28:39 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/24 12:28:44 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Optimally sorts a stack of three different numbers. A proper operation is
performed depending on the position of the biggest value.
*/
void	sort_three(t_lst_node **head_a)
{
	t_lst_node	*node;
	int			max;

	node = *head_a;
	max = node->value;
	while (node)
	{
		if (node->value > max)
			max = node->value;
		node = node->next;
	}
	while (!is_sorted(head_a))
	{
		node = *head_a;
		if (node->value == max)
			rotate(head_a, 'a');
		else if (node->next->value == max)
			rotate_rev(head_a, 'a');
		else if (node->next->next->value == max)
			swap(head_a, 'a');
	}
}

/*
Optimally sorts a stack of four different numbers.
All its utils are in sort_four_utils.c. It performs a maximum
of 5 operation to sort. It sorts by identifying permutation categories,
that are described in README.md or in sort_four_utils.c functions.
*/
void	sort_four(t_lst_node **head_a, t_lst_node **head_b)
{
	int			*ids;

	while (!is_sorted(head_a))
	{
		ids = get_array_from_lst(head_a);
		if (is_loopy(ids, 1) || is_swarotty(ids))
		{
			if (((*head_a)->aim_id == 3 && !is_swarotty(ids))
				|| is_swarotty(ids) == 'r')
				rotate(head_a, 'a');
			else
				rotate_rev(head_a, 'a');
		}
		else if (is_swappy(ids))
			swap(head_a, 'a');
		else if ((*head_a)->aim_id == 0)
		{
			push(head_b, head_a, 'b');
			sort_three(head_a);
			push(head_a, head_b, 'a');
		}
		else
			handle_antiloopies(head_a, ids);
		free(ids);
	}
}

/*
The main algorithm that sorts stacks of any size, except 2, 3 or 4. 
*/
void	main_algorithm(t_lst_node **head_a, t_lst_node **head_b)
{
	push(head_b, head_a, 'b');
	if (lstlen(head_a) > 4)
		push(head_b, head_a, 'b');
	while (lstlen(head_a) > 4)
	{
		get_targets(head_a, head_b);
		compare_to_median(head_a, head_b);
		calc_push_costs(head_a, head_b);
		push_a_to_b(head_a, head_b, find_cheapest(head_a));
	}
	get_aim_ids(head_a);
	sort_four(head_a, head_b);
	get_global_aim_ids(head_a, head_b);
	while (*head_b)
	{
		get_targets_back(head_a, head_b);
		compare_to_median(head_a, head_b);
		push_b_to_a(head_a, head_b, *head_b);
	}
	compare_to_median(head_a, head_b);
	get_node_to_top(head_a, get_min_max(head_a, -1), 'a');
}
