/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_unset.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 18:35:51 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/09 10:59:59 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

int	builtin_unset(char **args, char ***env)
{
	int	idx;
	int	i;

	i = 0;
	while (args[++i])
	{
		idx = find_env_var(*env, args[i]);
		if (idx < 0)
			continue ;
		free((*env)[idx]);
		while ((*env)[idx])
		{
			(*env)[idx] = (*env)[idx + 1];
			idx++;
		}
	}
	return (0);
}
