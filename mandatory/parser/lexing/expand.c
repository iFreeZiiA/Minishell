/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 16:42:22 by jjorda           #+#    #+#             */
/*   Updated: 2025/08/09 16:42:22 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

t_list	*ft_lex_new(t_shell *shell)
{
	t_list	*tokens;

	tokens = ft_lex_simple(shell);
	if (!tokens)
		return (NULL);
	return (tokens);
}
