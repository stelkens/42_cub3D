/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 11:12:36 by tstelken          #+#    #+#             */
/*   Updated: 2025/05/15 11:45:18 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*p;
	unsigned char	cha;

	i = 0;
	p = (unsigned char *) s;
	cha = c;
	if (n == 0)
		return (NULL);
	while (i < n)
	{
		if (p[i] == cha)
			return ((void *)s);
		else
		{
			i++;
			s++;
		}
	}
	return (NULL);
}
