/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 11:49:55 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/05 11:49:56 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Counts words within a string, separated by given character.
This function is used before split to determine number of arguments,
if the input is a string.
*/
int	count_words(char *str, char c)
{
	int	count;
	int	i;

	if (!str)
		return (0);
	count = 0;
	i = 0;
	while (str[i])
	{
		if ((i == 0 || str[i - 1] == c) && str[i] != c)
			count++;
		i++;
	}
	return (count);
}

/*
Converts numeric string into long. 
Eliminates different variants of a number e.g. 01, 1, +1 are all the same. 
*/
long	ft_atol(char *str)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	result = 0;
	while (str[i] >= '0' && str[i] <= '9')
		result = result * 10 + (str[i++] - '0');
	return (result * sign);
}

/*Frees the result of ft_split, when it is no longer needed.*/
void	free_split(char **split, int size)
{
	int	i;

	i = 0;
	while (i < size)
		free(split[i++]);
	free(split);
}

/*
Core of ft_split, handles extracting words from a string, and allocates them,
in an array of strings separately. It is excluded from ft_split, 
so that it complies with the norm.
*/
static int	handle_split(char **result, char *str, char c)
{
	int	word_start;
	int	ids[3];

	ids[0] = 0;
	ids[1] = 0;
	while (str[ids[0]])
	{
		if ((ids[0] == 0 || str[ids[0] - 1] == c) && str[ids[0]] != c)
		{
			word_start = ids[0];
			while (str[ids[0]] && str[ids[0]] != c)
				ids[0]++;
			result[ids[1]] = malloc(ids[0] - word_start + 1);
			if (!result[ids[1]])
				return (free_split(result, ids[1]), 0);
			ids[2] = 0;
			while (word_start < ids[0])
				result[ids[1]][ids[2]++] = str[word_start++];
			result[ids[1]][ids[2]] = '\0';
			ids[1]++;
		}
		else
			ids[0]++;
	}
	return (result[ids[1]] = NULL, 1);
}

/*Checks exceptions and initiates handle_split*/
char	**ft_split(char *str, char c)
{
	char	**result;

	if (!str)
		return (NULL);
	result = malloc((count_words(str, c) + 1) * sizeof(char *));
	if (!result || !handle_split(result, str, c))
		return (NULL);
	return (result);
}
