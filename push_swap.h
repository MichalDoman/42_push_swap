/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/28 13:36:22 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/28 13:36:25 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef struct s_lst_node
{
	int					id;
	int					aim_id;
	int					value;
	int					target;
	int					is_above_med;
	int					push_cost;
	struct s_lst_node	*prev;
	struct s_lst_node	*next;
}	t_lst_node;

//input_validation.c [4/5]
int			is_input_valid(int len, char **input);

//general_utils.c [5/5]
int			count_words(char *s, char c);
long		ft_atol(char *str);
void		free_split(char **split, int size);
char		**ft_split(char *s, char c);

//lst_operations.c [5/5]
void		init_list(t_lst_node **head, int lst_len, char **values);
void		adjust_indexes(t_lst_node **head);
t_lst_node	*get_min_max(t_lst_node **head, int flag);
void		get_aim_ids(t_lst_node **head);
void		get_global_aim_ids(t_lst_node **head_a, t_lst_node **head_b);

//lst_utils.c [3/5]
int			lstlen(t_lst_node **head);
void		free_list(t_lst_node **head);
int			*get_array_from_lst(t_lst_node **head);

//operations.c [5/5]
void		swap(t_lst_node **head, char c);
void		push(t_lst_node **dest_head, t_lst_node **src_head, char c);
void		rotate(t_lst_node **head, char c);
void		rotate_rev(t_lst_node **head, char c);
void		apply_both(t_lst_node **head_a, t_lst_node **head_b, char c);

//sort.c [5/5]
void		get_targets(t_lst_node **head_a, t_lst_node **head_b);
void		get_targets_back(t_lst_node **head_a, t_lst_node **head_b);
void		calc_push_costs(t_lst_node **head_a, t_lst_node **head_b);
void		push_a_to_b(t_lst_node **a, t_lst_node **b, t_lst_node *node);
void		push_b_to_a(t_lst_node **a, t_lst_node **b, t_lst_node *node);

//sort_utils.c [5/5]
void		compare_to_median(t_lst_node **head_a, t_lst_node **head_b);
t_lst_node	*find_cheapest(t_lst_node **head);
int			is_sorted(t_lst_node **head);
t_lst_node	*get_target_node(t_lst_node **head, int target_id);
void		get_node_to_top(t_lst_node **head, t_lst_node *node, char c);

//algorithms.c  [3/5]
void		sort_three(t_lst_node **head_a);
void		sort_four(t_lst_node **head_a, t_lst_node **head_b);
void		main_algorithm(t_lst_node **head_a, t_lst_node **head_b);

//sort_four_utils.c [5/5]
int			is_loopy(int *ids, int direction);
int			is_swappy(int *ids);
int			*simulate_operation(int	*ids, char c);
char		is_swarotty(int *ids);
void		handle_antiloopies(t_lst_node **head_a, int *ids);

#endif
