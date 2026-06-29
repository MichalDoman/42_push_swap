/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 12:05:23 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/05 12:05:24 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Perform sa or sb. The character in the arguments
has to be 'a' or 'b' accordingly, for correct output.
*/
void	swap(t_lst_node **head, char c)
{
	t_lst_node	*node_1;
	t_lst_node	*node_2;

	node_1 = *head;
	if (!node_1 || !node_1->next)
		return ;
	node_2 = node_1->next;
	node_1->next = node_2->next;
	if (node_1->next)
		node_1->next->prev = node_1;
	node_1->prev = node_2;
	node_2->next = node_1;
	node_2->prev = NULL;
	*head = node_2;
	adjust_indexes(head);
	if (c == 'a')
		write(1, "sa\n", 3);
	else if (c == 'b')
		write(1, "sb\n", 3);
}

/*
Perform pa or pb. The character in the arguments
has to be 'a' or 'b' accordingly, for correct output.
First list has to be destination, second one source.
E.g push(head_a, head_b, 'a') performs pa and prints 'pa'.
*/
void	push(t_lst_node **dest_head, t_lst_node **src_head, char c)
{
	t_lst_node	*node_cut;
	t_lst_node	*node_moved;

	node_cut = *src_head;
	node_moved = *dest_head;
	if (!node_cut)
		return ;
	*src_head = node_cut->next;
	if (*src_head)
		(*src_head)->prev = NULL;
	adjust_indexes(src_head);
	node_cut->next = node_moved;
	if (node_moved)
		node_moved->prev = node_cut;
	*dest_head = node_cut;
	adjust_indexes(dest_head);
	write(1, "p", 1);
	write(1, &c, 1);
	write(1, "\n", 1);
}

/*
Perform ra or rb. The character in the arguments
has to be 'a' or 'b' accordingly, for correct output.
*/
void	rotate(t_lst_node **head, char c)
{
	t_lst_node	*node_1;
	t_lst_node	*node_2;

	node_1 = *head;
	if (!node_1 || !node_1->next)
		return ;
	node_2 = node_1->next;
	while (node_2->next)
		node_2 = node_2->next;
	node_1->next->prev = NULL;
	*head = node_1->next;
	node_2->next = node_1;
	node_1->prev = node_2;
	node_1->next = NULL;
	adjust_indexes(head);
	if (c == 'a')
		write(1, "ra\n", 3);
	else if (c == 'b')
		write(1, "rb\n", 3);
}

/*
Perform rra or rrb. The character in the arguments
has to be 'a' or 'b' accordingly, for correct output.
*/
void	rotate_rev(t_lst_node **head, char c)
{
	t_lst_node	*node_1;
	t_lst_node	*node_2;

	node_1 = *head;
	if (!node_1 || !node_1->next)
		return ;
	node_2 = node_1->next;
	while (node_2->next)
		node_2 = node_2->next;
	node_2->prev->next = NULL;
	node_2->prev = NULL;
	node_2->next = node_1;
	node_1->prev = node_2;
	*head = node_2;
	adjust_indexes(head);
	if (c == 'a')
		write(1, "rra\n", 4);
	else if (c == 'b')
		write(1, "rrb\n", 4);
}

/*
Perform rr, rrr or ss. The character in the arguments
has to be 's' for ss, 'r' for rr and 'R' for rrr.
*/
void	apply_both(t_lst_node **head_a, t_lst_node **head_b, char c)
{
	if (c == 's')
	{
		swap(head_a, 's');
		swap(head_b, 's');
		write(1, "ss\n", 3);
	}
	else if (c == 'r')
	{
		rotate(head_a, 'r');
		rotate(head_b, 'r');
		write(1, "rr\n", 3);
	}
	else if (c == 'R')
	{
		rotate_rev(head_a, 'r');
		rotate_rev(head_b, 'r');
		write(1, "rrr\n", 4);
	}
}
