/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 14:56:00 by alearroy          #+#    #+#             */
/*   Updated: 2025/04/08 18:21:31 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/* Fills code with str modulo 256; fails on non numbers and on overflow. */
static int	ft_parse_status(const char *str, int *code)
{
	unsigned long long	value;
	unsigned long long	limit;
	int					negative;

	while (ft_isspace(*str))
		str++;
	negative = (*str == '-');
	if (*str == '-' || *str == '+')
		str++;
	if (!ft_isdigit(*str))
		return (0);
	limit = (unsigned long long)LLONG_MAX + negative;
	value = 0;
	while (ft_isdigit(*str))
	{
		if (value > (limit - (*str - '0')) / 10)
			return (0);
		value = value * 10 + (*str++ - '0');
	}
	while (ft_isspace(*str))
		str++;
	*code = value % 256;
	if (negative)
		*code = (256 - *code) % 256;
	return (!*str);
}

/* Only raises should_exit: the caller frees everything and leaves. */
int	builtin_exit(char **args, t_env *env)
{
	int	code;

	if (env->shell && isatty(STDIN_FILENO))
		ft_putendl_fd("exit", 2);
	code = env->last_exit_code;
	if (args[1] && !ft_parse_status(args[1], &code))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putendl_fd(": numeric argument required", 2);
		code = 2;
	}
	else if (args[1] && args[2])
		return (ft_error("exit", "too many arguments"), 1);
	env->should_exit = 1;
	return (code);
}
