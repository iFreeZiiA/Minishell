/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 10:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 10:31:28 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/minishell.h"

/* End of input (Ctrl-D): the shell leaves. */
int	ft_exit_check(char *input, int is_interactive)
{
	if (input)
		return (0);
	if (is_interactive)
		ft_putstr_fd("exit\n", 2);
	return (-1);
}

/*
** Reads byte by byte so that nothing is consumed past the newline: commands
** reading stdin must get the rest of a piped script.
*/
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

char	*ft_read_input(int is_interactive)
{
	if (is_interactive)
		return (readline("\001\033[1;35m\002minishell$ \001\033[0m\002"));
	return (ft_read_fd_line(STDIN_FILENO));
}

void	ft_error(const char *context, const char *message)
{
	ft_putstr_fd("minishell: ", 2);
	if (context)
	{
		ft_putstr_fd((char *)context, 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putendl_fd((char *)message, 2);
}

int	ft_validate_input(char *input, t_shell *shell, int is_interactive)
{
	if (ft_is_empty_ws(input))
		return (1);
	if (ft_validate_quotes_in_input(input) == 0
		&& ft_validate_substitutions(input) == 0)
		return (0);
	shell->env->last_exit_code = EXIT_SYNTAX;
	if (!is_interactive)
		return (-1);
	return (1);
}
