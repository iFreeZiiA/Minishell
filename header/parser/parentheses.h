/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parentheses.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 00:00:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/09 11:21:23 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARENTHESES_H
# define PARENTHESES_H

# include "../minishell.h"

/* *************************** PARENTHESES PARSING ************************** */

t_ast_node	*ft_parse_group(t_shell *shell, t_list *start, t_list *end);
t_ast_node	*ft_parse_logical_with_parens(t_shell *shell, t_list *start,
				t_list *end);

/* ************************** DETECTION FUNCTIONS *************************** */

/* ***************************** FIND FUNCTIONS ***************************** */

t_list		*ft_find_matching_paren(t_list *start);

/* ************************** VALIDATION FUNCTIONS ************************** */

/* **************************** UTILITY FUNCTIONS *************************** */

t_ast_node	*ft_create_operator_node(t_node_type op_type, t_ast_node *left,
				t_ast_node *right);

#endif
