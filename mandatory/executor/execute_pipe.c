/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipe.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 15:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:41:47 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/* Runs one pipeline stage in a forked child; never returns. */
void	child_process(t_list *cmd_l, int in, int out, t_env *env)
{
	t_ast_node	*node;
	t_shell		*shell;

	setup_execution_signals();
	ft_setup_child_fds(in, out);
	node = cmd_l->content.generic;
	shell = env->shell;
	while (cmd_l->prev)
		cmd_l = cmd_l->prev;
	free_command_list(cmd_l);
	if (node->type == NODE_COMMAND)
		ft_run_in_child((t_command *)node->data, env);
	ft_exit_shell(shell, executor_from_ast(node, env));
}

int	execute_pipe(t_list *cmd_h, t_env *env)
{
	pid_t	*pids;
	int		count;

	pids = malloc(sizeof(pid_t) * ft_lstsize(cmd_h));
	if (!pids)
		return (1);
	count = ft_execute_pipe_loop(cmd_h, pids, env);
	if (count == -1)
		return (free(pids), 1);
	wait_all_pids(pids, count, env);
	free(pids);
	return (env->last_exit_code);
}
