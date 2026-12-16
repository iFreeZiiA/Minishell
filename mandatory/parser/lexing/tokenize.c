/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 18:30:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/06 22:11:31 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

/* Pushes in front: ft_lex_simple reverses the list once at the end. */
int	ft_add_tok(t_list **tokens, char *value, t_token_type type)
{
	t_token	*token;
	t_list	*node;

	token = ft_new_token(value, type);
	node = ft_lstnew_tok(token);
	if (!node)
	{
		free(value);
		free(token);
		return (-1);
	}
	node->next = *tokens;
	if (*tokens)
		(*tokens)->prev = node;
	*tokens = node;
	return (0);
}

static t_list	*ft_reverse_tokens(t_list *tokens)
{
	t_list	*head;
	t_list	*next;

	head = NULL;
	while (tokens)
	{
		next = tokens->next;
		tokens->next = tokens->prev;
		tokens->prev = next;
		head = tokens;
		tokens = next;
	}
	return (head);
}

static int	ft_process_operator(t_list **tokens, char *line, int *i)
{
	char	*op;

	op = ft_ext_op(line, i);
	if (ft_add_tok(tokens, op, ft_get_op_type(op)) == -1)
		return (-1);
	return (0);
}

static int	ft_process_word(t_list **tokens, char *line, int *i)
{
	char	*word;

	word = ft_ext_word(line, i);
	if (ft_add_tok(tokens, word, TOKEN_WORD) == -1)
		return (-1);
	return (0);
}

t_list	*ft_lex_simple(t_shell *shell)
{
	t_list	*tokens;
	char	*line;
	int		i;

	if (!shell || !shell->current_line)
		return (NULL);
	tokens = NULL;
	line = shell->current_line;
	i = 0;
	while (line[i])
	{
		ft_skip_sp(line, &i);
		if (!line[i])
			break ;
		if (ft_is_operator(line[i]))
		{
			if (ft_process_operator(&tokens, line, &i) == -1)
				return (ft_lstfree_t(tokens));
		}
		else
			if (ft_process_word(&tokens, line, &i) == -1)
				return (ft_lstfree_t(tokens));
	}
	return (ft_reverse_tokens(tokens));
}
