/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_four_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 12:29:12 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/14 12:29:31 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Checks if current permutation of 4 numbers is loopy.
It means that it is enough to use ra or rra to sort it.
*/
int	is_loopy(int *ids, int direction)
{
	int	aim_id_drops;
	int	i;

	aim_id_drops = 0;
	i = 0;
	while (i + 1 < 4)
	{
		if (ids[i] > ids[i + 1])
			aim_id_drops++;
		i++;
	}
	if (ids[i] > ids[0])
		aim_id_drops++;
	if (direction == -1)
		return (aim_id_drops == 3);
	return (aim_id_drops == 1);
}

/*
Checks if current permutation of 4 numbers is swappy.
It means that after one sa operation at the begining,
the permutation changes to loopy.
*/
int	is_swappy(int *ids)
{
	int	ids_cpy[4];
	int	temp;
	int	i;

	i = 0;
	while (i < 4)
	{
		ids_cpy[i] = ids[i];
		i++;
	}
	temp = ids_cpy[0];
	ids_cpy[0] = ids_cpy[1];
	ids_cpy[1] = temp;
	if (is_loopy(ids_cpy, 1))
		return (1);
	return (0);
}

/*
Simulates rotatations on a copy of a list of
aim_ids. It is required to identify types of permutaions
without doing any operations.
*/
int	*simulate_operation(int	*ids, char c)
{
	int	*ids_cpy;

	ids_cpy = malloc(4 * sizeof(int));
	if (c == 'r')
	{
		ids_cpy[0] = ids[1];
		ids_cpy[1] = ids[2];
		ids_cpy[2] = ids[3];
		ids_cpy[3] = ids[0];
	}
	else if (c == 'R')
	{
		ids_cpy[0] = ids[3];
		ids_cpy[1] = ids[0];
		ids_cpy[2] = ids[1];
		ids_cpy[3] = ids[2];
	}
	else if (c == '2')
	{
		ids_cpy[0] = ids[2];
		ids_cpy[1] = ids[3];
		ids_cpy[2] = ids[0];
		ids_cpy[3] = ids[1];
	}
	return (ids_cpy);
}

/*
Checks if current permutation of 4 numbers is swarotty.
It means that after ra, rra or double rotation, the permutation will change
to swappy. 
*/
char	is_swarotty(int *ids)
{
	int	*ids_mod;

	if (ids[0] == 0 && ids[1] == 1)
		return ('\0');
	ids_mod = simulate_operation(ids, 'r');
	if (is_swappy(ids_mod))
		return (free(ids_mod), 'r');
	free(ids_mod);
	ids_mod = simulate_operation(ids, 'R');
	if (is_swappy(ids_mod))
		return (free(ids_mod), 'R');
	free(ids_mod);
	ids_mod = simulate_operation(ids, '2');
	if (is_swappy(ids_mod))
		return (free(ids_mod), '2');
	return (free(ids_mod), '\0');
}

/*
Handles the last two permutation of antiloopies (reverse loopy)
that are not handled by previous functions.
*/
void	handle_antiloopies(t_lst_node **head_a, int *ids)
{
	if (ids[0] == 1)
		rotate(head_a, 'a');
	else
		swap(head_a, 'a');
}
