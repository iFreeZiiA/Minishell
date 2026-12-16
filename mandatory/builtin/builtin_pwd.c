/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_pwd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 14:59:41 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/09 10:59:59 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/* Falls back to PWD when the current directory has been removed. */
int	builtin_pwd(t_env *env)
{
	char	*cwd;
	char	*known;

	cwd = getcwd(NULL, 0);
	known = cwd;
	if (!known)
		known = ft_env_get(env, "PWD");
	if (!known)
		return (ft_error("pwd", strerror(errno)), 1);
	ft_printf("%s\n", known);
	free(cwd);
	return (0);
}
