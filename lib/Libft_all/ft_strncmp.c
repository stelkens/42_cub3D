/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:49:23 by tstelken          #+#    #+#             */
/*   Updated: 2025/11/30 13:52:02 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if (n == 0)
		return (0);
	if (!s1 && !s2)
		return (0);
	if (!s1 && s2)
		return (-(unsigned char) s2[i]);
	if (s1 && !s2)
		return ((unsigned char) s1[i]);
	while ((unsigned char) s1[i] == (unsigned char) s2[i]
		&& i < n - 1 && (s1[i] && s2[i] != 0))
	{
		i++;
	}
	return ((unsigned char) s1[i] - (unsigned char) s2[i]);
}
