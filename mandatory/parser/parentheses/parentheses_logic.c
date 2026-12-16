/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parentheses_logic.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alearroy <alearroy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 23:33:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 16:01:13 by alearroy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

/**
 * @brief Traite un token pour la recherche d'opérateur
 */
static void	ft_process_token_for_operator(t_list *current, int *paren_depth,
		int *min_precedence, t_list **result)
{
	t_token	*token;

	token = current->content.token;
	if (token->type == TOKEN_PAREN_OPEN)
		(*paren_depth)++;
	else if (token->type == TOKEN_PAREN_CLOSE)
		(*paren_depth)--;
	else if (*paren_depth == 0 && (ft_is_logical_operator_token(token)
			|| token->type == TOKEN_PIPE))
	{
		if (ft_get_operator_precedence(token->type) <= *min_precedence)
		{
			*min_precedence = ft_get_operator_precedence(token->type);
			*result = current;
		}
	}
}

/**
 * @brief Trouve l'opérateur de plus faible précédence en dehors des parenthèses
 * @param start Début de la recherche
 * @param end Fin de la recherche
 * @return t_list* Token de l'opérateur trouvé ou NULL
 */
static t_list	*ft_find_operator_outside_parens(t_list *start, t_list *end)
{
	t_list	*current;
	t_list	*result;
	int		paren_depth;
	int		min_precedence;

	result = NULL;
	min_precedence = 999;
	paren_depth = 0;
	current = start;
	while (current && current != end->next)
	{
		if (current->type == TYPE_TOKEN)
			ft_process_token_for_operator(current, &paren_depth,
				&min_precedence, &result);
		current = current->next;
	}
	return (result);
}

/**
 * @brief Vérifie et traite les parenthèses complètes
 */
static t_ast_node	*ft_process_full_parentheses(t_shell *shell, t_list *start,
		t_list *end)
{
	t_list		*close_paren;
	t_list		*redirs;
	t_ast_node	*node;
	t_ast_node	*holder;

	close_paren = ft_find_matching_paren(start);
	if (!close_paren)
		return (NULL);
	node = ft_parse_group(shell, start, close_paren);
	if (!node || close_paren == end)
		return (node);
	redirs = close_paren->next;
	holder = ft_parse_simple_command_precedence(shell, redirs, end);
	if (!holder)
		return (ft_free_ast(node), NULL);
	node->data = holder->data;
	free(holder);
	return (node);
}

/**
 * @brief Parse une expression logique en tenant compte des parenthèses
 * @param shell Structure shell
 * @param start Début de la liste de tokens
 * @param end Fin de la liste de tokens
 * @return t_ast_node* Nœud AST de l'expression
 */
t_ast_node	*ft_parse_logical_with_parens(t_shell *shell, t_list *start,
		t_list *end)
{
	t_list		*op_token;
	t_ast_node	*left;
	t_ast_node	*right;
	t_ast_node	*node;

	if (!shell || !start || !end)
		return (NULL);
	op_token = ft_find_operator_outside_parens(start, end);
	if (!op_token && start->content.token->type == TOKEN_PAREN_OPEN)
		return (ft_process_full_parentheses(shell, start, end));
	if (!op_token)
		return (ft_parse_simple_command_precedence(shell, start, end));
	left = ft_parse_logical_with_parens(shell, start, op_token->prev);
	right = NULL;
	if (left)
		right = ft_parse_logical_with_parens(shell, op_token->next, end);
	node = NULL;
	if (left && right)
		node = ft_create_operator_node(
				ft_tok_to_node(op_token->content.token->type), left, right);
	if (!node)
		return (ft_free_ast(left), ft_free_ast(right), NULL);
	return (node);
}

/**
 * @brief Traite les parenthèses dans une expression et retourne l'AST approprié
 * @param shell Structure shell
 * @param tokens Liste de tokens
 * @return t_ast_node* Nœud AST de l'expression traitée
 */
t_ast_node	*ft_handle_parentheses_in_expression(t_shell *shell, t_list *tokens)
{
	if (!shell || !tokens)
		return (NULL);
	if (ft_validate_parentheses_balance(tokens) != 0)
		return (NULL);
	if (!ft_has_parentheses(tokens))
		return (ft_parse_logical_expression(shell, tokens, ft_lstlast(tokens)));
	return (ft_parse_logical_with_parens(shell, tokens, ft_lstlast(tokens)));
}
