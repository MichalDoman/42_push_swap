/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_validation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 11:59:50 by mdomansk          #+#    #+#             */
/*   Updated: 2026/01/05 11:59:53 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Check if the value is within INT limits.
First condition checks for long limits, so that atol does not have UB.
This function is run, after digit validation.
*/
static int	is_valid_range(char *str)
{
	long	temp;
	int		str_len;

	str_len = 0;
	while (str[str_len])
		str_len++;
	if (str_len > 11)
		return (0);
	temp = ft_atol(str);
	if (temp > INT_MAX || temp < INT_MIN)
		return (0);
	return (1);
}

/*
Checks if input contains only digits, or minus or plus sign at index 0.
Second condition checks for empty input or only '-' or '+' sign,
not followed by numbers.
*/
static int	is_valid_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (is_valid_range(str));
}

/*
Check if value exists more than once in the input.
It compares values converted to long. It is performed after
digit and range validation, so that atol is safe.
*/
static int	has_duplicate(char *value, int len, char **input)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (i < len)
	{
		if (ft_atol(value) == ft_atol(input[i]))
			count++;
		i++;
	}
	return (count > 1);
}

/*
Validate input. Check for duplicate values after verifying,
whether they are all valid.
int len: number of values in the input.
*/
int	is_input_valid(int len, char **input)
{
	int	i;

	i = 0;
	while (i < len)
	{
		if (!is_valid_number(input[i]))
			return (0);
		i++;
	}
	i = 0;
	while (i < len)
	{
		if (has_duplicate(input[i], len, input))
			return (0);
		i++;
	}
	return (1);
}
