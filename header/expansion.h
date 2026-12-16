/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# define EXP_SPLIT 1
# define EXP_GLOB 2
# define EXP_HEREDOC 4
/* Stands for a quoted '*' while the word is matched against file names. */
# define QUOTED_STAR '\002'

typedef struct s_word
{
	t_env			*env;
	char			*str;
	size_t			len;
	size_t			cap;
	int				quoted;
	int				flags;
	char			quote;
	t_match_data	*out;
}	t_word;

void	ft_expand_word(t_env *env, const char *raw, int flags,
			t_match_data *out);
void	ft_expand_dollar(t_word *word, const char *raw, size_t *i);
void	ft_word_add(t_word *word, char c);
void	ft_word_flush(t_word *word);
void	ft_push_field(t_word *word);
int		ft_array_init(t_match_data *data);
void	ft_array_push(t_match_data *data, char *str);

#endif
