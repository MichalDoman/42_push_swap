/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:54:24 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/08 13:54:28 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	remove_node(t_fd_node **head, int fd)
{
	t_fd_node	*node;

	node = *head;
	while (node)
	{
		if (node->fd == fd)
		{
			if (node->prev)
				node->prev->next = node->next;
			else
				*head = node->next;
			if (node->next)
				node->next->prev = node->prev;
			free(node->content);
			free(node);
			return ;
		}
		node = node->next;
	}
}

int	ft_strlen(char *str)
{
	int	len;

	if (!str)
		return (0);
	len = 0;
	while (str[len])
		len++;
	return (len);
}

int	has_new_line(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strndup(char *str, int size)
{
	int		i;
	char	*dup;

	if (!str)
		return (NULL);
	dup = malloc(ft_strlen(str) + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < size)
	{
		dup[i] = str[i];
		i++;
	}
	return (dup[i] = '\0', dup);
}

char	*gnl_strjoin(char *s1, char *s2)
{
	char	*result;
	int		len_1;
	int		len_2;
	int		i;
	int		j;

	if (!s1 && !s2)
		return (NULL);
	len_1 = ft_strlen(s1);
	len_2 = ft_strlen(s2);
	result = malloc(len_1 + len_2 + 1);
	if (!result)
		return (free(s1), NULL);
	i = -1;
	while (++i < len_1)
		result[i] = s1[i];
	j = -1;
	while (++j < len_2)
		result[i + j] = s2[j];
	if (s1)
		free(s1);
	return (result[i + j] = '\0', result);
}
