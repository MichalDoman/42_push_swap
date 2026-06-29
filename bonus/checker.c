/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 14:03:50 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/24 14:03:51 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

/*Checks if two strings are the same*/
static int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if (s1[i] != s2[i])
			return (0);
		i++;
	}
	return (s1[i] == s2[i]);
}

/*
Applies appropriate operations based on the standard input.
Returns 1 if an operation has been applied, 
or 0 if the operation name is incorrect.
*/
static int	do_operation(t_lst_node **head_a, t_lst_node **head_b, char *line)
{
	if (ft_strcmp(line, "pa\n"))
		push(head_a, head_b);
	else if (ft_strcmp(line, "pb\n"))
		push(head_b, head_a);
	else if (ft_strcmp(line, "ra\n"))
		rotate(head_a);
	else if (ft_strcmp(line, "rb\n"))
		rotate(head_b);
	else if (ft_strcmp(line, "rr\n"))
		apply_both(head_a, head_b, 'r');
	else if (ft_strcmp(line, "rra\n"))
		rotate_rev(head_a);
	else if (ft_strcmp(line, "rrb\n"))
		rotate_rev(head_b);
	else if (ft_strcmp(line, "rrr\n"))
		apply_both(head_a, head_b, 'R');
	else if (ft_strcmp(line, "sa\n"))
		swap(head_a);
	else if (ft_strcmp(line, "sb\n"))
		swap(head_b);
	else if (ft_strcmp(line, "ss\n"))
		apply_both(head_a, head_b, 's');
	else
		return (0);
	return (1);
}

/*
Takes a pointer to first node on the list.
Checks if the stack is sorted.
*/
static int	is_sorted(t_lst_node **head)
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
Reads standard input and executes operations until all lines are read.
If executing all the oparations result in a sorted stack, 
writes "OK", else "KO".
*/
static void	checker(t_lst_node **head_a, t_lst_node **head_b,
		int lst_len, char **split)
{
	char	*line;

	init_list(head_a, lst_len, split);
	line = get_next_line(0);
	while (line)
	{
		if (!do_operation(head_a, head_b, line))
		{
			write(2, "Error\n", 6);
			free(line);
			free_list(head_a);
			free_list(head_b);
			return ;
		}
		free(line);
		line = get_next_line(0);
	}
	if (is_sorted(head_a) && !*head_b)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free(line);
	free_list(head_a);
	if (*head_b)
		free_list(head_b);
}

/*
Main checker function that validates input and parse it when necessary.
If input is valid, runs checker, if not writes "Error\n".
*/
int	main(int argc, char **argv)
{
	t_lst_node	*head_a;
	t_lst_node	*head_b;
	int			lst_len;
	char		**split;

	head_a = NULL;
	head_b = NULL;
	if (argc < 2 || (argc == 2 && !argv[1][0]))
		return (0);
	split = argv + 1;
	lst_len = argc - 1;
	if (argc == 2)
	{
		lst_len = count_words(argv[1], ' ');
		split = ft_split(argv[1], ' ');
	}
	if (is_input_valid(lst_len, split))
		checker(&head_a, &head_b, lst_len, split);
	else
		write(2, "Error\n", 6);
	if (argc == 2)
		free_split(split, lst_len);
	return (0);
}
