/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 22:50:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 13:28:19 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"
#include <sys/wait.h>

/**
 * @brief Lit une ligne du heredoc depuis stdin
 * @param delimiter Délimiteur de fin
 * @return char* Ligne lue ou NULL si délimiteur trouvé
 */
char	*ft_read_heredoc_line(void)
{
	if (isatty(STDIN_FILENO))
		return (readline("> "));
	return (ft_read_fd_line(STDIN_FILENO));
}

/**
 * @brief Accumule les lignes du heredoc
 * @param content Contenu existant  
 * @param line Nouvelle ligne
 * @return char* Nouveau contenu
 */

/**
 * @brief Écrit le contenu dans le pipe
 * @param content Contenu à écrire
 * @param write_fd Descripteur d'écriture
 * @return int 0 succès, -1 erreur
 */

/**
 * @brief Traite un heredoc complet - crée un fichier temporaire
 * @param redir Redirection heredoc
 * @return int File descriptor du fichier temporaire, -1 erreur
 */
static void	ft_write_line(t_env *env, int fd, const char *line, int expand)
{
	t_match_data	out;

	if (!expand)
		ft_putstr_fd((char *)line, fd);
	else if (ft_array_init(&out))
	{
		ft_expand_word(env, line, EXP_HEREDOC, &out);
		if (out.count)
			ft_putstr_fd(out.matches[0], fd);
		ft_free_arr(out.matches);
	}
	ft_putchar_fd('\n', fd);
}

static void	ft_fill_heredoc(t_env *env, int fd, const char *delimiter,
		int expand)
{
	char	*line;

	if (isatty(STDIN_FILENO))
		setup_heredoc_signals();
	line = ft_read_heredoc_line();
	while (line && g_sig != SIGINT && ft_strcmp(line, delimiter))
	{
		ft_write_line(env, fd, line, expand);
		free(line);
		line = ft_read_heredoc_line();
	}
	if (!line && g_sig != SIGINT)
		ft_error("warning", "here-document delimited by end-of-file");
	free(line);
	restore_interactive_signals();
}

/* A quoted delimiter is unquoted and disables expansion in the body. */
static int	ft_remove_quotes(char *word)
{
	char	*dst;
	char	quote;
	int		quoted;

	dst = word;
	quote = 0;
	quoted = 0;
	while (*word)
	{
		if (!quote && (*word == '\'' || *word == '"'))
		{
			quote = *word;
			quoted = 1;
		}
		else if (*word == quote)
			quote = 0;
		else
			*dst++ = *word;
		word++;
	}
	*dst = '\0';
	return (quoted);
}

/* The body goes to an unlinked temporary file; returns a read fd on it. */
int	ft_handle_heredoc(t_redir *redir, t_env *env)
{
	char	path[64];
	char	*suffix;
	int		out;
	int		in;
	int		expand;

	suffix = ft_itoa(getpid());
	ft_strlcpy(path, "/tmp/.minishell_heredoc_", sizeof(path));
	ft_strlcat(path, suffix, sizeof(path));
	free(suffix);
	unlink(path);
	out = open(path, O_CREAT | O_EXCL | O_WRONLY | O_CLOEXEC, 0600);
	if (out == -1)
		return (ft_error(path, strerror(errno)), -1);
	in = open(path, O_RDONLY | O_CLOEXEC);
	unlink(path);
	expand = !ft_remove_quotes(redir->file);
	ft_fill_heredoc(env, out, redir->file, expand);
	close(out);
	return (in);
}
