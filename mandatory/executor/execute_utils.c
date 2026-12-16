/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 15:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 14:30:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/* export NAME=value keeps its value as a single word. */
static int	ft_expansion_flags(char **raw, int i)
{
	char	*equal;
	size_t	len;

	equal = ft_strchr(raw[i], '=');
	if (i == 0 || ft_strcmp(raw[0], "export") || !equal)
		return (EXP_SPLIT | EXP_GLOB);
	len = equal - raw[i];
	if (len && raw[i][len - 1] == '+')
		len--;
	if (ft_is_identifier(raw[i], len))
		return (0);
	return (EXP_SPLIT | EXP_GLOB);
}

void	ft_expand_command_args(t_command *cmd, t_env *env)
{
	t_match_data	out;
	int				i;

	if (!cmd || !cmd->args || !env || !ft_array_init(&out))
		return ;
	i = 0;
	while (cmd->args[i])
	{
		ft_expand_word(env, cmd->args[i], ft_expansion_flags(cmd->args, i),
			&out);
		i++;
	}
	ft_free_arr(cmd->args);
	cmd->args = out.matches;
}

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strcmp(cmd, "echo") || !ft_strcmp(cmd, "cd"))
		return (1);
	if (!ft_strcmp(cmd, "pwd") || !ft_strcmp(cmd, "export"))
		return (1);
	if (!ft_strcmp(cmd, "unset") || !ft_strcmp(cmd, "env"))
		return (1);
	if (!ft_strcmp(cmd, "exit"))
		return (1);
	return (0);
}
