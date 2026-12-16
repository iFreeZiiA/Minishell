/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:56:49 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 13:05:36 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/minishell.h"

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	int		is_interactive;
	int		status;

	(void)argc;
	(void)argv;
	if (ft_setup(&shell, envp) == -1)
		return (EXIT_FAILURE);
	setup_interactive_signals();
	is_interactive = isatty(STDIN_FILENO);
	shell.env->shell = &shell;
	while (ft_handle_input(&shell, is_interactive) != -1)
		g_sig = 0;
	status = shell.env->last_exit_code;
	ft_cleanup(&shell, 0);
	rl_clear_history();
	return (status);
}
