/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:54:16 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/08 13:54:17 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static t_fd_node	*get_node(t_fd_node **head, int fd)
{
	t_fd_node	*node;

	node = *head;
	while (node)
	{
		if (node->fd == fd)
			return (node);
		node = node->next;
	}
	node = malloc(sizeof(t_fd_node));
	if (!node)
		return (NULL);
	node->fd = fd;
	node->content = NULL;
	node->prev = NULL;
	node->next = *head;
	if (*head)
		(*head)->prev = node;
	*head = node;
	return (node);
}

static void	read_to_node(t_fd_node **node, int fd)
{
	char		*buffer;
	char		*temp;
	ssize_t		bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return ;
	while (!has_new_line((*node)->content))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
			break ;
		buffer[bytes_read] = '\0';
		temp = gnl_strjoin((*node)->content, buffer);
		if (!temp)
			break ;
		(*node)->content = temp;
	}
	free(buffer);
}

static void	get_line(t_fd_node **node, char **line)
{
	char	*temp;
	int		len;
	int		left_content_len;

	len = 0;
	while ((*node)->content[len] && (*node)->content[len] != '\n')
		len++;
	if ((*node)->content[len] == '\n')
		len++;
	*line = ft_strndup((*node)->content, len);
	if (!*line)
		return ;
	left_content_len = ft_strlen((*node)->content) - len;
	temp = ft_strndup((*node)->content + len, left_content_len);
	if (!temp)
		return ;
	free((*node)->content);
	(*node)->content = temp;
}

char	*get_next_line(int fd)
{
	static t_fd_node	*head;
	t_fd_node			*node;
	char				*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = get_node(&head, fd);
	if (!node)
		return (NULL);
	read_to_node(&node, fd);
	if (!node->content || node->content[0] == '\0')
		return (remove_node(&head, fd), NULL);
	get_line(&node, &line);
	return (line);
}
