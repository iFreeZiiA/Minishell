/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 14:48:15 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/08 19:21:28 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

static char	*get_cd_target(char **args, t_env *env)
{
	char	*name;
	char	*target;

	if (args[1] && args[2])
		return (ft_error("cd", "too many arguments"), NULL);
	name = NULL;
	if (!args[1])
		name = "HOME";
	else if (!ft_strcmp(args[1], "-"))
		name = "OLDPWD";
	if (!name)
		return (args[1]);
	target = ft_env_get(env, name);
	if (!target && !args[1])
		ft_error("cd", "HOME not set");
	else if (!target)
		ft_error("cd", "OLDPWD not set");
	else if (args[1])
		ft_putendl_fd(target, 1);
	return (target);
}

int	builtin_cd(char **args, t_env *env)
{
	char	*target;
	char	*oldpwd;
	char	*newpwd;

	target = get_cd_target(args, env);
	if (!target)
		return (1);
	oldpwd = getcwd(NULL, 0);
	if (*target && chdir(target) != 0)
	{
		ft_error(target, strerror(errno));
		free(oldpwd);
		return (1);
	}
	newpwd = getcwd(NULL, 0);
	if (oldpwd)
		update_env_var(&env->env_vars, "OLDPWD", oldpwd);
	if (newpwd)
		update_env_var(&env->env_vars, "PWD", newpwd);
	free(oldpwd);
	free(newpwd);
	return (0);
}
