/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parentheses_parse.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 23:32:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:01:13 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

/**
 * @brief Extrait les tokens entre deux positions (exclusif)
 * @param start Token de début (exclu)
 * @param end Token de fin (exclu)
 * @return t_list* Nouvelle liste contenant les tokens entre start et end
 */

/**
 * @brief Crée un nœud de groupe AST
 */

/**
 * @brief Parse le contenu d'un groupe de parenthèses
 * @param shell Structure shell
 * @param start Token de parenthèse ouvrante
 * @param end Token de parenthèse fermante
 * @return t_ast_node* Nœud AST du groupe parsé
 */
t_ast_node	*ft_parse_group(t_shell *shell, t_list *start, t_list *end)
{
	t_ast_node	*node;
	t_ast_node	*inner;

	if (!shell || !start || !end || start->next == end)
		return (NULL);
	inner = ft_parse_logical_with_parens(shell, start->next, end->prev);
	if (!inner)
		return (NULL);
	node = ft_create_operator_node(NODE_GROUP, inner, NULL);
	if (!node)
		ft_free_ast(inner);
	return (node);
}
