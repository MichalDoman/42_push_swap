/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdomansk <mdomansk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:54:33 by mdomansk          #+#    #+#             */
/*   Updated: 2025/12/08 13:54:34 by mdomansk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>

typedef struct s_fd_node
{
	int					fd;
	char				*content;
	struct s_fd_node	*prev;
	struct s_fd_node	*next;
}	t_fd_node;

char		*get_next_line(int fd);
void		remove_node(t_fd_node **head, int fd);
char		*gnl_strjoin(char *s1, char *s2);
int			ft_strlen(char *str);
int			has_new_line(char *str);
char		*ft_strndup(char *str, int size);

#endif
