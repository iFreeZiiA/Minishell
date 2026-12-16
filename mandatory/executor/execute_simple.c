/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_simple.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 15:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:42:06 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/* Builtins (and bare redirections) run in the shell: std fds are restored. */
static int	ft_execute_in_parent(t_command *cmd, t_env *env)
{
	int	saved[2];
	int	result;

	saved[0] = dup(STDIN_FILENO);
	saved[1] = dup(STDOUT_FILENO);
	result = 1;
	if (apply_redirections(cmd->redirs, env) == 0)
	{
		result = 0;
		if (cmd->args[0])
			result = run_builtin(cmd->args, env);
	}
	dup2(saved[0], STDIN_FILENO);
	dup2(saved[1], STDOUT_FILENO);
	close(saved[0]);
	close(saved[1]);
	return (result);
}

int	ft_wait_status(pid_t pid)
{
	int	status;

	if (waitpid(pid, &status, 0) == -1)
		return (1);
	if (!WIFSIGNALED(status))
		return (WEXITSTATUS(status));
	if (WTERMSIG(status) == SIGQUIT)
		ft_putstr_fd("Quit (core dumped)\n", 2);
	if (WTERMSIG(status) == SIGINT)
	{
		g_sig = SIGINT;
		ft_putchar_fd('\n', 2);
	}
	return (128 + WTERMSIG(status));
}

int	execute_command(t_command *cmd, t_env *env)
{
	pid_t	pid;
	int		status;

	ft_expand_command_args(cmd, env);
	if (!cmd->args[0] || is_builtin(cmd->args[0]))
		return (ft_execute_in_parent(cmd, env));
	pid = fork();
	if (pid == -1)
		return (perror("minishell: fork"), 1);
	if (pid == 0)
	{
		setup_execution_signals();
		if (apply_redirections(cmd->redirs, env) != 0)
			ft_exit_shell(env->shell, 1);
		ft_execute_child_command(cmd, env);
	}
	setup_waiting_signals();
	status = ft_wait_status(pid);
	restore_interactive_signals();
	return (status);
}

/* Directly nested groups share one subshell; returns the group content. */
static t_ast_node	*ft_enter_group(t_ast_node *node, t_env *env)
{
	t_command	*holder;

	while (node->type == NODE_GROUP)
	{
		holder = node->data;
		if (holder && apply_redirections(holder->redirs, env) != 0)
			ft_exit_shell(env->shell, 1);
		node = node->left;
	}
	return (node);
}

/* A parenthesised group runs in a subshell. */
int	ft_execute_group(t_ast_node *node, t_env *env)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid == -1)
		return (perror("minishell: fork"), 1);
	if (pid == 0)
	{
		setup_execution_signals();
		node = ft_enter_group(node, env);
		ft_exit_shell(env->shell, executor_from_ast(node, env));
	}
	setup_waiting_signals();
	status = ft_wait_status(pid);
	restore_interactive_signals();
	return (status);
}
