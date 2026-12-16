/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 15:30:00 by jjorda            #+#    #+#             */
/*   Updated: 2025/08/07 23:33:39 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WILDCARD_H
# define WILDCARD_H

# include "../minishell.h"
# include <dirent.h>
# include <sys/stat.h>

/* ----------------------------- WILDCARD MAIN ----------------------------- */

/* ---------------------------- WILDCARD MATCH ----------------------------- */

int		ft_match_pattern(const char *pattern, const char *filename);

/* ---------------------------- WILDCARD FILES ----------------------------- */

char	**ft_get_matching_files(const char *pattern);

/* --------------------------- WILDCARD UTILS ----------------------------- */

#endif
