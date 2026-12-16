/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjorda <jjorda@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/11 21:31:29 by jjorda            #+#    #+#             */
/*   Updated: 2024/09/27 16:25:05 by jjorda           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

/**
 * Extracts a substring from the given string, starting at the specified index
 * and with a specified length.
 * 
 * @param s The string to extract the substring from.
 * @param start The starting index of the substring.
 * @param len The maximum length of the substring.
 * @return The substring, or NULL if malloc fails or invalid parameters are
 * provided.
 * 
 * Note: Memory for the substring is allocated using malloc().
 *       If malloc fails, the function returns NULL.
 */
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	skipped;
	size_t	size;
	char	*substr;

	if (!s)
		return (NULL);
	skipped = 0;
	while (skipped < start && s[skipped])
		skipped++;
	size = 0;
	while (skipped == start && size < len && s[start + size])
		size++;
	substr = malloc((size + 1) * sizeof(char));
	if (!substr)
		return ((char *) ft_mallocfailed("ft_substr"));
	ft_memcpy(substr, s + skipped, size);
	substr[size] = '\0';
	return (substr);
}
