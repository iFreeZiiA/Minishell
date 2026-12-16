/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../header/minishell.h"

/* Can tok follow prev? closed is set after a ')'. */
static int	ft_can_follow(t_token *prev, t_token *tok, int closed)
{
	if (tok->type == TOKEN_WORD && !ft_strcmp(tok->value, "&"))
		return (0);
	if (prev && ft_is_redir_tok(prev))
		return (tok->type == TOKEN_WORD);
	if (tok->type == TOKEN_WORD)
		return (!closed);
	if (tok->type == TOKEN_PAREN_OPEN)
		return (!prev || ft_is_op_token(prev)
			|| prev->type == TOKEN_PAREN_OPEN);
	if (ft_is_redir_tok(tok))
		return (1);
	return (prev && (prev->type == TOKEN_WORD
			|| prev->type == TOKEN_PAREN_CLOSE));
}

int	ft_check_grammar(t_list *tokens)
{
	t_token	*prev;
	t_token	*tok;
	int		depth;
	int		closed;

	prev = NULL;
	depth = 0;
	closed = 0;
	while (tokens)
	{
		tok = tokens->content.token;
		depth += (tok->type == TOKEN_PAREN_OPEN);
		depth -= (tok->type == TOKEN_PAREN_CLOSE);
		if (depth < 0 || !ft_can_follow(prev, tok, closed))
			return (ft_print_syntax_error_bash(tok), EXIT_SYNTAX);
		closed = (tok->type == TOKEN_PAREN_CLOSE
				|| (closed && !ft_is_op_token(tok)));
		prev = tok;
		tokens = tokens->next;
	}
	if (depth || ft_is_redir_tok(prev) || ft_is_op_token(prev))
		return (ft_print_syntax_error_bash(NULL), EXIT_SYNTAX);
	return (0);
}
