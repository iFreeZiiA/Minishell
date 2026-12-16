/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 12:56:49 by alearroy          #+#    #+#             */
/*   Updated: 2025/08/06 20:00:49 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../header/minishell.h"

/**
 * @brief Helper function to join three strings
 * 
 * @param s1 First string
 * @param s2 Second string
 * @param s3 Third string
 * @return char* Joined string, NULL on error
 */
char	*ft_strjoin_three(const char *s1, const char *s2, const char *s3)
{
	char	*temp;
	char	*result;

	if (!s1 || !s2 || !s3)
		return (NULL);
	temp = ft_strjoin(s1, s2);
	if (!temp)
		return (NULL);
	result = ft_strjoin(temp, s3);
	free(temp);
	return (result);
}

/* Value of a variable, or NULL when unset. The string is not a copy. */
char	*ft_env_get(t_env *env, const char *key)
{
	int		idx;
	char	*equal;

	idx = find_env_var(env->env_vars, key);
	if (idx < 0)
		return (NULL);
	equal = ft_strchr(env->env_vars[idx], '=');
	if (!equal)
		return (NULL);
	return (equal + 1);
}

int	ft_is_identifier(const char *s, size_t len)
{
	size_t	i;

	if (!len || (!ft_isalpha(s[0]) && s[0] != '_'))
		return (0);
	i = 1;
	while (i < len)
	{
		if (!ft_isalnum(s[i]) && s[i] != '_')
			return (0);
		i++;
	}
	return (1);
}
