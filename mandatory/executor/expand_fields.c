/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_fields.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2026/12/16 16:00:00 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

int	ft_array_init(t_match_data *data)
{
	data->count = 0;
	data->capacity = 8;
	data->matches = ft_calloc(data->capacity, sizeof(char *));
	return (data->matches != NULL);
}

/* Takes ownership of str. */
void	ft_array_push(t_match_data *data, char *str)
{
	char	**bigger;

	if (str && data->count + 1 >= data->capacity)
	{
		bigger = ft_calloc(data->capacity * 2, sizeof(char *));
		if (!bigger)
		{
			free(str);
			return ;
		}
		ft_memcpy(bigger, data->matches, data->count * sizeof(char *));
		free(data->matches);
		data->matches = bigger;
		data->capacity *= 2;
	}
	if (str)
		data->matches[data->count++] = str;
}

static void	ft_restore_stars(char *str)
{
	while (*str)
	{
		if (*str == QUOTED_STAR)
			*str = '*';
		str++;
	}
}

static int	ft_push_matches(t_word *word)
{
	char	**matches;
	int		i;

	if (!(word->flags & EXP_GLOB) || !word->str
		|| !ft_strchr(word->str, '*'))
		return (0);
	matches = ft_get_matching_files(word->str);
	if (!matches)
		return (0);
	i = 0;
	while (matches[i])
		ft_array_push(word->out, matches[i++]);
	free(matches);
	return (i);
}

void	ft_push_field(t_word *word)
{
	char	*field;

	if (ft_push_matches(word))
		return ;
	if (word->len)
		field = ft_substr(word->str, 0, word->len);
	else
		field = ft_strdup("");
	if (field)
		ft_restore_stars(field);
	ft_array_push(word->out, field);
}
