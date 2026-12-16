/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 18:11:02 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:42:17 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

void	close_pipe_and_update(int *prev, int *pipe_fd)
{
	close(pipe_fd[1]);
	*prev = pipe_fd[0];
}

void	wait_all_pids(pid_t *pids, int count, t_env *env)
{
	int	i;

	setup_waiting_signals();
	i = 0;
	while (i < count - 1)
		waitpid(pids[i++], NULL, 0);
	env->last_exit_code = ft_wait_status(pids[i]);
	restore_interactive_signals();
}

/* Returns, in the child, the fd to use as stdout (-1 for the last stage). */
int	ft_create_pipe_and_fork(t_list *cmd_h, pid_t *pids, int *prev, int i)
{
	int	pipe_fd[2];

	pipe_fd[1] = -1;
	if (cmd_h->next && pipe(pipe_fd) == -1)
		return (perror("minishell: pipe"), -2);
	pids[i] = fork();
	if (pids[i] == 0)
	{
		if (cmd_h->next)
			close(pipe_fd[0]);
		return (pipe_fd[1]);
	}
	if (*prev != -1)
		close(*prev);
	*prev = -1;
	if (cmd_h->next)
		close_pipe_and_update(prev, pipe_fd);
	if (pids[i] < 0)
		return (perror("minishell: fork"), -2);
	return (0);
}

int	ft_execute_pipe_loop(t_list *cmd_h, pid_t *pids, t_env *env)
{
	int	prev;
	int	i;
	int	out;

	i = 0;
	prev = -1;
	while (cmd_h)
	{
		out = ft_create_pipe_and_fork(cmd_h, pids, &prev, i);
		if (out == -2)
		{
			if (prev != -1)
				close(prev);
			return (-1);
		}
		if (pids[i] == 0)
		{
			free(pids);
			child_process(cmd_h, prev, out, env);
		}
		cmd_h = cmd_h->next;
		i++;
	}
	return (i);
}
