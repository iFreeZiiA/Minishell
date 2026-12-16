/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 18:25:02 by jjorda            #+#    #+#             */
/*   Updated: 2025/01/17 18:25:02 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

void	ft_setup_child_fds(int in, int out)
{
	if (in != -1)
	{
		dup2(in, STDIN_FILENO);
		close(in);
	}
	if (out != -1)
	{
		dup2(out, STDOUT_FILENO);
		close(out);
	}
}

static int	ft_path_error(const char *name)
{
	struct stat	info;

	if (!ft_strchr(name, '/'))
		return (ft_error(name, "command not found"), 127);
	if (stat(name, &info) != 0)
		return (ft_error(name, strerror(errno)), 126 + (errno != ENOTDIR));
	if (S_ISDIR(info.st_mode))
		return (ft_error(name, "Is a directory"), 126);
	if (access(name, X_OK) != 0)
		return (ft_error(name, strerror(errno)), 126);
	return (0);
}

/* Replaces the child with the program, or exits with the bash status. */
void	ft_execute_child_command(t_command *cmd, t_env *env)
{
	char	*cmd_path;
	int		status;

	cmd_path = get_path(cmd->args[0], env->env_vars);
	status = 127;
	if (!cmd_path)
		ft_error(cmd->args[0], "command not found");
	else
		status = ft_path_error(cmd_path);
	if (cmd_path && !status)
	{
		execve(cmd_path, cmd->args, env->env_vars);
		ft_error(cmd->args[0], strerror(errno));
		status = 126;
	}
	free(cmd_path);
	ft_exit_shell(env->shell, status);
}

/* Expands, redirects and runs a command inside an already forked child. */
void	ft_run_in_child(t_command *cmd, t_env *env)
{
	ft_expand_command_args(cmd, env);
	if (apply_redirections(cmd->redirs, env) != 0)
		ft_exit_shell(env->shell, 1);
	if (!cmd->args[0])
		ft_exit_shell(env->shell, 0);
	if (is_builtin(cmd->args[0]))
		ft_exit_shell(env->shell, run_builtin(cmd->args, env));
	ft_execute_child_command(cmd, env);
}
