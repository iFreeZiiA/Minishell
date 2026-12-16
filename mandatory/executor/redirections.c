/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 15:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 15:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

static int	ft_open_on(const char *file, int flags, int target)
{
	int	fd;

	fd = open(file, flags, 0644);
	if (fd < 0)
		return (ft_error(file, strerror(errno)), 1);
	if (dup2(fd, target) < 0)
		return (perror("minishell: dup2"), close(fd), 1);
	close(fd);
	return (0);
}

static int	ft_open_redir(t_redir *r, const char *file)
{
	if (r->type == REDIR_IN)
		return (ft_open_on(file, O_RDONLY, STDIN_FILENO));
	if (r->type == REDIR_OUT)
		return (ft_open_on(file, O_CREAT | O_WRONLY | O_TRUNC,
				STDOUT_FILENO));
	return (ft_open_on(file, O_CREAT | O_WRONLY | O_APPEND, STDOUT_FILENO));
}

static int	ft_apply_one(t_redir *r, t_env *env)
{
	t_match_data	target;
	int				result;

	if (r->type == REDIR_HEREDOC)
		return (dup2(r->fd, STDIN_FILENO) < 0);
	if (!ft_array_init(&target))
		return (1);
	ft_expand_word(env, r->file, EXP_SPLIT | EXP_GLOB, &target);
	if (target.count != 1)
	{
		ft_error(r->file, "ambiguous redirect");
		result = 1;
	}
	else
		result = ft_open_redir(r, target.matches[0]);
	ft_free_arr(target.matches);
	return (result);
}

int	apply_redirections(t_list *redirs, t_env *env)
{
	while (redirs)
	{
		if (ft_apply_one(redirs->content.redir, env) != 0)
			return (1);
		redirs = redirs->next;
	}
	return (0);
}
