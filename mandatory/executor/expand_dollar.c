/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

static void	ft_add_value(t_word *word, const char *value)
{
	while (value && *value)
	{
		if ((word->flags & EXP_SPLIT) && !word->quote && ft_is_space(*value))
			ft_word_flush(word);
		else if (*value == '*' && word->quote)
			ft_word_add(word, QUOTED_STAR);
		else
			ft_word_add(word, *value);
		value++;
	}
}

static void	ft_add_status(t_word *word)
{
	char	*status;

	status = ft_itoa(word->env->last_exit_code);
	ft_add_value(word, status);
	free(status);
}

static void	ft_add_named(t_word *word, const char *raw, size_t *i)
{
	size_t	len;
	char	*name;

	len = 1;
	while (ft_isalnum(raw[*i + 1 + len]) || raw[*i + 1 + len] == '_')
		len++;
	name = ft_substr(raw, *i + 1, len);
	if (name)
		ft_add_value(word, ft_env_get(word->env, name));
	free(name);
	*i += len;
}

/* raw[*i] is a '$'; *i is left on the last character consumed. */
void	ft_expand_dollar(t_word *word, const char *raw, size_t *i)
{
	char	next;

	next = raw[*i + 1];
	if (next == '?')
	{
		ft_add_status(word);
		(*i)++;
	}
	else if (ft_isalpha(next) || next == '_')
		ft_add_named(word, raw, i);
	else if (ft_isdigit(next))
		(*i)++;
	else if (word->quote || (word->flags & EXP_HEREDOC)
		|| (next != '\'' && next != '"'))
		ft_word_add(word, '$');
}
