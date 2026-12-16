/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexing.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 11:43:30 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/06 22:11:31 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXING_H
# define LEXING_H

/* ---------------------------------- ERR ----------------------------------- */

/**
 * @brief Sets a status code and returns NULL
 * 
 * @param p_status Pointer to status variable
 * @param status Status code to set
 * @return void* Always NULL
 */

/**
 * @brief Frees an entire token list
 * 
 * @param tok_h Head of the token list
 * @return void* Always NULL
 */
void			*ft_lstfree_t(t_list *tok_h);

/**
 * @brief Creates a new token error
 * 
 * @param token The token to check
 * @param ret Return value
 * @return int The return value
 */

/**
 * @brief Performs basic syntax validation on the token list
 * 
 * @param shell The shell structure
 * @return int 0 on success, negative value on error
 */

/* --------------------------------- UTILS ---------------------------------- */

// Fonctions utilitaires de base
int				ft_is_operator(char c);
// int				ft_is_separator(char c);
int				ft_is_space(char c);
void			ft_skip_sp(char *line, int *i);
t_token			*ft_new_token(char *value, t_token_type type);

// Fonctions d'extraction
char			*ft_ext_word(char *line, int *i);
char			*ft_ext_op(char *line, int *i);
t_token_type	ft_get_op_type(char *op);

// Fonctions de traitement des quotes

// Fonctions de tokenisation
int				ft_add_tok(t_list **tokens, char *value, t_token_type type);
t_list			*ft_lex_simple(t_shell *shell);

// Fonctions d'expansion variables

// Fonctions d'expansion finale

/* --------------------------------- LEXING --------------------------------- */

/**
 * @brief Main lexing function - point d'entrée principal
 * 
 * @param shell The shell structure
 * @return t_list* Head of the token list, NULL on error
 */
t_list			*ft_lex_new(t_shell *shell);

#endif
