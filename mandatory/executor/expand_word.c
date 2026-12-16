/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_word.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

void	ft_word_add(t_word *word, char c)
{
	char	*bigger;

	if (word->len + 1 >= word->cap)
	{
		bigger = ft_calloc(word->cap * 2 + 32, 1);
		if (!bigger)
			return ;
		if (word->str)
			ft_memcpy(bigger, word->str, word->len);
		free(word->str);
		word->str = bigger;
		word->cap = word->cap * 2 + 32;
	}
	word->str[word->len++] = c;
	word->str[word->len] = '\0';
}

/* Ends the current field. An empty one only counts if it was quoted. */
void	ft_word_flush(t_word *word)
{
	if (word->len || word->quoted)
		ft_push_field(word);
	word->len = 0;
	word->quoted = 0;
	if (word->str)
		word->str[0] = '\0';
}

static void	ft_expand_char(t_word *word, const char *raw, size_t *i)
{
	char	c;
	int		literal;

	c = raw[*i];
	literal = (word->flags & EXP_HEREDOC) != 0;
	if (!literal && !word->quote && (c == '\'' || c == '"'))
	{
		word->quote = c;
		word->quoted = 1;
	}
	else if (!literal && c == word->quote)
		word->quote = 0;
	else if (c == '$' && word->quote != '\'')
		ft_expand_dollar(word, raw, i);
	else if (c == '*' && word->quote)
		ft_word_add(word, QUOTED_STAR);
	else
		ft_word_add(word, c);
}

/* Appends to out the fields produced by the raw word. */
void	ft_expand_word(t_env *env, const char *raw, int flags,
		t_match_data *out)
{
	t_word	word;
	size_t	i;

	ft_bzero(&word, sizeof(t_word));
	word.env = env;
	word.flags = flags;
	word.quoted = (flags & EXP_HEREDOC) != 0;
	word.out = out;
	i = 0;
	while (raw[i])
	{
		ft_expand_char(&word, raw, &i);
		i++;
	}
	ft_word_flush(&word);
	free(word.str);
}
