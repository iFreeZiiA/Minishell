/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   precedence_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:45:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/06 20:53:02 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../header/minishell.h"

t_token	*ft_create_token_copy_precedence(t_list *curr)
{
	t_token	*token_copy;

	token_copy = malloc(sizeof(t_token));
	if (!token_copy)
		return (NULL);
	token_copy->type = curr->content.token->type;
	token_copy->value = ft_strdup(curr->content.token->value);
	if (!token_copy->value)
	{
		free(token_copy);
		return (NULL);
	}
	return (token_copy);
}

/* Built from the end so that each insertion is immediate. */
static int	ft_prepend_copy(t_list **list, t_list *original)
{
	t_list	*node;
	t_token	*copy;

	copy = ft_create_token_copy_precedence(original);
	node = ft_lstnew_tok(copy);
	if (!node)
	{
		if (copy)
			free(copy->value);
		free(copy);
		return (0);
	}
	node->next = *list;
	if (*list)
		(*list)->prev = node;
	*list = node;
	return (1);
}

/* Built from the end so that each insertion is immediate. */
t_list	*ft_create_token_sublist_precedence(t_list *start, t_list *end)
{
	t_list	*result;

	if (!start || !end)
		return (NULL);
	result = NULL;
	while (end && end != start->prev)
	{
		if (!ft_prepend_copy(&result, end))
		{
			ft_lstfree_t(result);
			return (NULL);
		}
		end = end->prev;
	}
	return (result);
}

void	ft_free_token_sublist_precedence(t_list *sublist)
{
	t_list	*curr;
	t_list	*next;

	curr = sublist;
	while (curr)
	{
		next = curr->next;
		if (curr->content.token)
		{
			free(curr->content.token->value);
			free(curr->content.token);
		}
		free(curr);
		curr = next;
	}
}
