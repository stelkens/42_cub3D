/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup_ary.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 14:08:18 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 14:33:24 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*Duplicates an char **s */
char	**ft_strdup_ary(const char **s)
{
	char	**dup;
	int		i;
	size_t	len;

	if (!s || !*s)
		return (NULL);
	len = 0;
	while (s[len])
		++len;
	dup = ft_calloc(len + 1, sizeof(char *));
	if (!dup)
		return (NULL);
	i = -1;
	while (s[++i])
	{
		dup[i] = ft_strdup(s[i]);
		if (!dup[i])
		{
			ft_free_array(&dup);
			return (NULL);
		}
	}
	dup[i] = NULL;
	return (dup);
}
