/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:08:19 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../header/minishell.h"

/**
 * @brief Vérifie si un token est un fichier de redirection
 * @param current Token actuel
 * @param prev Token précédent
 * @return bool true si c'est un fichier de redirection
 */
bool	ft_is_redirection_file(t_list *current, t_list *prev)
{
	if (!current || !prev || current->content.token->type != TOKEN_WORD)
		return (false);
	return (ft_is_redir_tok(prev->content.token));
}
