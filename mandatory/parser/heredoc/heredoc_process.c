/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_process.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 22:55:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/07 23:33:39 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

/**
 * @brief Traite tous les heredocs d'une commande
 * @param cmd Commande contenant les redirections
 * @return int 0 succès, -1 erreur
 */
int	ft_process_heredocs(t_command *cmd, t_env *env)
{
	t_list	*current;
	t_redir	*redir;
	int		heredoc_fd;

	if (!cmd || !cmd->redirs)
		return (0);
	current = cmd->redirs;
	while (current)
	{
		if (current->type == TYPE_REDIR)
		{
			redir = current->content.redir;
			if (redir && redir->type == REDIR_HEREDOC)
			{
				heredoc_fd = ft_handle_heredoc(redir, env);
				if (heredoc_fd == -1)
					return (-1);
				redir->fd = heredoc_fd;
				if (g_sig == SIGINT)
					return (-1);
			}
		}
		current = current->next;
	}
	return (0);
}

/* Creates the first free temporary name; O_EXCL never reuses a file. */
int	ft_create_temp(char *path, size_t size)
{
	char	*number;
	int		fd;
	int		i;

	i = 0;
	fd = -1;
	while (fd == -1 && i < 1000)
	{
		number = ft_itoa(i++);
		ft_strlcpy(path, "/tmp/.minishell_heredoc_", size);
		if (number)
			ft_strlcat(path, number, size);
		free(number);
		fd = open(path, O_CREAT | O_EXCL | O_WRONLY | O_CLOEXEC, 0600);
		if (fd == -1 && errno != EEXIST)
			break ;
	}
	return (fd);
}
