/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 18:58:25 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/09 16:49:20 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

static void	ft_print_entry(const char *entry)
{
	ft_putstr_fd("declare -x ", 1);
	while (*entry && *entry != '=')
		ft_putchar_fd(*entry++, 1);
	if (*entry)
	{
		ft_putstr_fd("=\"", 1);
		while (*++entry)
		{
			if (*entry == '"' || *entry == '\\' || *entry == '$')
				ft_putchar_fd('\\', 1);
			ft_putchar_fd(*entry, 1);
		}
		ft_putchar_fd('"', 1);
	}
	ft_putchar_fd('\n', 1);
}

/* Selection by name order, without reordering the environment itself. */
static int	print_export(char **env)
{
	char	*last;
	char	*next;
	int		i;

	last = NULL;
	while (1)
	{
		next = NULL;
		i = -1;
		while (env[++i])
			if ((!last || ft_strcmp(env[i], last) > 0)
				&& (!next || ft_strcmp(env[i], next) < 0))
				next = env[i];
		if (!next)
			return (0);
		ft_print_entry(next);
		last = next;
	}
}

/* NAME declares, NAME=value sets, NAME+=value appends. */
static void	ft_assign(char ***env, const char *name, char *equal, int append)
{
	char	*old;
	char	*value;

	old = NULL;
	if (append && find_env_var(*env, name) >= 0)
		old = ft_strchr((*env)[find_env_var(*env, name)], '=');
	if (old)
		value = ft_strjoin(old + 1, equal + 1);
	else
		value = ft_strdup(equal + 1);
	if (value)
		update_env_var(env, name, value);
	free(value);
}

/* NAME declares, NAME=value sets, NAME+=value appends. */
static int	ft_process_export_arg(char *arg, char ***env)
{
	char	*equal;
	char	*name;
	size_t	len;
	int		append;

	equal = ft_strchr(arg, '=');
	len = ft_strlen(arg);
	if (equal)
		len = equal - arg;
	append = (equal && len && arg[len - 1] == '+');
	len -= append;
	if (!ft_is_identifier(arg, len))
		return (0);
	name = ft_substr(arg, 0, len);
	if (!name)
		return (1);
	if (equal)
		ft_assign(env, name, equal, append);
	else if (find_env_var(*env, name) < 0)
		add_new_var(env, ft_strdup(name));
	free(name);
	return (1);
}

int	builtin_export(char **args, char ***env)
{
	int	i;
	int	status;

	if (!args[1])
		return (print_export(*env));
	status = 0;
	i = 0;
	while (args[++i])
	{
		if (!ft_process_export_arg(args[i], env))
		{
			ft_putstr_fd("minishell: export: `", 2);
			ft_putstr_fd(args[i], 2);
			ft_putendl_fd("': not a valid identifier", 2);
			status = 1;
		}
	}
	return (status);
}
