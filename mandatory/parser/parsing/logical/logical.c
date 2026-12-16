/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logical.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 00:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/08 19:14:54 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../header/minishell.h"

/**
 * @brief Checks if token is a logical operator
 * 
 * @param token Token to check
 * @return bool true if logical operator
 */
bool	ft_is_logical_operator_token(t_token *token)
{
	if (!token)
		return (false);
	if (token->type == TOKEN_AND)
		return (true);
	if (token->type == TOKEN_OR)
		return (true);
	return (false);
}
/**
 * @brief Gets operator precedence for parsing
 * 
 * @param type Token type
 * @return int Precedence level (higher = more priority)
 */

int	ft_get_operator_precedence(t_token_type type)
{
	if (type == TOKEN_PIPE)
		return (2);
	if (type == TOKEN_AND)
		return (1);
	if (type == TOKEN_OR)
		return (1);
	return (0);
}
