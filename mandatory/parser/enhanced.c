/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enhanced.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 17:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 10:59:59 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../header/minishell.h"

/**
 * @brief Détecte la présence de redirections dans les tokens
 * 
 * @param tokens Liste de tokens
 * @return bool true si redirections détectées
 */
static bool	ft_has_redirections(t_list *tokens)
{
	t_list	*curr;
	t_token	*token;

	curr = tokens;
	while (curr)
	{
		token = curr->content.token;
		if (ft_is_redir_tok(token))
			return (true);
		curr = curr->next;
	}
	return (false);
}

/**
 * @brief Traite les redirections et met à jour la commande
 * 
 * @param tokens Liste de tokens
 * @param shell Structure shell
 * @param cmd Structure commande à enrichir
 * @return int 0 succès, -1 erreur
 */
t_ast_node	*ft_create_enhanced_command(t_list *tokens, t_shell *shell)
{
	t_ast_node	*node;
	t_command	*cmd;
	char		**args;

	args = ft_extract_command_args_only(tokens,
			ft_count_command_args_only(tokens));
	if (!args)
		return (NULL);
	node = ft_new_simple_cmd(args);
	if (!node)
		return (ft_free_arr(args), NULL);
	cmd = (t_command *)node->data;
	if (ft_has_redirections(tokens) && (ft_parse_redir(shell, tokens, cmd) != 0
			|| ft_process_heredocs(cmd, shell->env) != 0))
	{
		ft_free_ast(node);
		return (NULL);
	}
	return (node);
}

/**
 * @brief Parser principal amélioré utilisant toutes les fonctions
 * Remplace l'ancienne version de ft_parser pour être plus complet
 * 
 * @param tokens Liste de tokens du lexer
 * @param shell Structure shell
 * @return t_ast_node* Noeud racine de l'AST ou NULL en cas d'erreur
 */
t_ast_node	*ft_enhanced_parser(t_list *tokens, t_shell *shell)
{
	if (!tokens)
		return (NULL);
	return (ft_parse_logical_with_parens(shell, tokens, ft_lstlast(tokens)));
}
