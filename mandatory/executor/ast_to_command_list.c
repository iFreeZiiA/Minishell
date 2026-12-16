/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_to_command_list.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 18:15:34 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/09 10:30:59 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/* Flattens a pipeline: each element of the list is one stage (an AST node). */
static void	ft_collect_stages(t_ast_node *ast, t_list **stages)
{
	t_content	content;

	if (ast->type == NODE_PIPE)
	{
		ft_collect_stages(ast->left, stages);
		ft_collect_stages(ast->right, stages);
		return ;
	}
	content.generic = ast;
	ft_lstadd_back(stages, content, TYPE_GENERIC);
}

t_list	*ast_to_command_list(t_ast_node *ast)
{
	t_list	*stages;

	stages = NULL;
	if (ast)
		ft_collect_stages(ast, &stages);
	return (stages);
}

static int	ft_execute_logical_node(t_ast_node *ast, t_env *env)
{
	int	status;

	status = executor_from_ast(ast->left, env);
	if (env->should_exit || g_sig == SIGINT)
		return (status);
	if ((ast->type == NODE_AND && status == 0)
		|| (ast->type == NODE_OR && status != 0))
		return (executor_from_ast(ast->right, env));
	return (status);
}

static int	ft_execute_node(t_ast_node *ast, t_env *env)
{
	t_list	*stages;
	int		status;

	if (ast->type == NODE_AND || ast->type == NODE_OR)
		return (ft_execute_logical_node(ast, env));
	if (ast->type == NODE_GROUP)
		return (ft_execute_group(ast, env));
	if (ast->type == NODE_COMMAND)
		return (execute_command((t_command *)ast->data, env));
	stages = ast_to_command_list(ast);
	if (!stages)
		return (1);
	status = execute_pipe(stages, env);
	free_command_list(stages);
	return (status);
}

int	executor_from_ast(t_ast_node *ast, t_env *env)
{
	if (!ast)
		return (1);
	env->last_exit_code = ft_execute_node(ast, env);
	return (env->last_exit_code);
}
