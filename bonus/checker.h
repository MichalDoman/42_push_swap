/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 14:05:52 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/24 14:05:53 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_H
# define CHECKER_H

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

//get_next_line.c
char		*get_next_line(int fd);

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

//checker_operations.c [5/5]
void		swap(t_lst_node **head);
void		push(t_lst_node **dest_head, t_lst_node **src_head);
void		rotate(t_lst_node **head);
void		rotate_rev(t_lst_node **head);
void		apply_both(t_lst_node **head_a, t_lst_node **head_b, char c);

#endif
