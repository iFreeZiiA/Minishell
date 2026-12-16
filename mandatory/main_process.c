/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_process.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 10:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:36:37 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/minishell.h"

int	ft_handle_parse_error(t_shell *shell, int parse_result, int is_interactive)
{
	if (g_sig == SIGINT)
		shell->env->last_exit_code = 128 + SIGINT;
	else if (parse_result == EXIT_SYNTAX)
		shell->env->last_exit_code = EXIT_SYNTAX;
	else
		shell->env->last_exit_code = EXIT_FAILURE;
	if (shell->ast)
	{
		ft_free_ast(shell->ast);
		shell->ast = NULL;
	}
	if (!is_interactive)
		return (-1);
	return (0);
}

int	ft_process_command(char *input, t_shell *shell, int is_interactive)
{
	int	parse_result;

	parse_result = ft_parse_input(input, shell);
	if (parse_result != 0 || !shell->ast)
		return (ft_handle_parse_error(shell, parse_result, is_interactive));
	executor_from_ast(shell->ast, shell->env);
	ft_free_ast(shell->ast);
	shell->ast = NULL;
	if (shell->env->should_exit)
		return (-1);
	return (0);
}

int	ft_handle_input(t_shell *shell, int is_interactive)
{
	char	*input;
	int		result;

	input = ft_read_input(is_interactive);
	if (g_sig == SIGINT)
		shell->env->last_exit_code = 128 + SIGINT;
	g_sig = 0;
	if (ft_exit_check(input, is_interactive) == -1)
		return (-1);
	shell->current_line = input;
	result = ft_validate_input(input, shell, is_interactive);
	if (result == 1)
		result = 0;
	else if (result == 0)
	{
		if (is_interactive)
			add_history(input);
		result = ft_process_command(input, shell, is_interactive);
	}
	free(input);
	shell->current_line = NULL;
	return (result);
}
