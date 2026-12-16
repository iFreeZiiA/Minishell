/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/minishell.h"

/* Doubles the buffer when full, so that long lines stay linear to read. */
static int	ft_reserve(char **line, size_t len, size_t *cap)
{
	char	*bigger;

	if (len + 1 < *cap)
		return (1);
	bigger = ft_calloc(*cap * 2 + 64, 1);
	if (!bigger)
		return (0);
	if (*line)
		ft_memcpy(bigger, *line, len);
	free(*line);
	*line = bigger;
	*cap = *cap * 2 + 64;
	return (1);
}

char	*ft_read_fd_line(int fd)
{
	char	*line;
	size_t	len;
	size_t	cap;
	char	c;

	len = 0;
	cap = 0;
	line = NULL;
	while (read(fd, &c, 1) == 1)
	{
		if (!ft_reserve(&line, len, &cap) || c == '\n')
			break ;
		line[len++] = c;
	}
	return (line);
}
