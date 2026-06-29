/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/28 13:36:13 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/28 13:36:15 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/*
void	print_list(t_lst_node **head)
{
	t_lst_node	*node;

	node = *head;
	printf("ID|AIM|VALUE\n");
	while (node)
	{
		printf("%d | %d |  %d  | ", node->id, node->aim_id, node->value);
		printf("push_cost = %d, target = %d, is_above_med = %d\n", 
		node->push_cost, node->target, node->is_above_med);
		if (!node->prev)
			printf("node->prev = NULL\n");
		else
			printf("node->prev = %d\n", node->prev->value);
		if (!node->next)
			printf("node->next = NULL\n");
		else
			printf("node->next = %d\n", node->next->value);
		printf("\n");
		node = node->next;
	}
}*/

/*
Initializes the list (because main() was over 25 lines),
Based on the length of the sequence of numbers, chooses
appropriate algorithm. After sorting, frees the list.
*/
void	choose_algorithm(t_lst_node **head_a, t_lst_node **head_b,
		int lst_len, char **split)
{
	init_list(head_a, lst_len, split);
	if (!is_sorted(head_a))
	{
		if (lst_len == 2)
			swap(head_a, 'a');
		else if (lst_len == 3)
			sort_three(head_a);
		else if (lst_len == 4)
			sort_four(head_a, head_b);
		else
			main_algorithm(head_a, head_b);
	}
	free_list(head_a);
}

/*
Main function of push_swap that initializes both stacks.
It validates the input and calculates its length. 
Writes "Error\n" if input is not valid, else runs the algorithm. 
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
		choose_algorithm(&head_a, &head_b, lst_len, split);
	else
		write(2, "Error\n", 6);
	if (argc == 2)
		free_split(split, lst_len);
	return (0);
}
