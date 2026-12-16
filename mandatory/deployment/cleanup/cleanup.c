/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 13:45:35 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:17:03 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

void	ft_freeenv(t_env *env)
{
	int	i;

	if (!env)
		return ;
	if (env->local_env)
		ft_free_vctr((void **) env->local_env);
	if (env->env_vars)
	{
		i = 0;
		while (env->env_vars[i])
		{
			free(env->env_vars[i]);
			i++;
		}
		free(env->env_vars);
	}
	free(env);
	env = NULL;
}

void	ft_cleanup(t_shell *shell, int status)
{
	if (!shell)
		return ;
	ft_freeenv(shell->env);
	shell->env = NULL;
	ft_lstfree_t(shell->token);
	shell->token = NULL;
	ft_free_ast(shell->ast);
	shell->ast = NULL;
	free(shell->current_line);
	shell->current_line = NULL;
	if (status)
		exit(status);
}

/* Used by forked children: release everything before leaving. */
void	ft_exit_shell(t_shell *shell, int status)
{
	ft_cleanup(shell, 0);
	rl_clear_history();
	exit(status);
}
