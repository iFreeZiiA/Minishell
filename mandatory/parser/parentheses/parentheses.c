/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parentheses.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 23:34:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:38:34 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

/**
 * @brief Crée un nœud d'opérateur avec deux enfants
 * @param op_type Type d'opérateur
 * @param left Nœud enfant gauche
 * @param right Nœud enfant droit
 * @return t_ast_node* Nouveau nœud d'opérateur
 */
t_ast_node	*ft_create_operator_node(t_node_type op_type, t_ast_node *left,
		t_ast_node *right)
{
	t_ast_node	*node;

	node = malloc(sizeof(t_ast_node));
	if (!node)
		return (NULL);
	node->type = op_type;
	node->data = NULL;
	node->left = left;
	node->right = right;
	return (node);
}
