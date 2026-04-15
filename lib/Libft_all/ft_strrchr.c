/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:03:58 by tstelken          #+#    #+#             */
/*   Updated: 2025/05/30 14:44:01 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int				i;
	char			*p_s;
	unsigned char	ch;

	ch = (unsigned char) c;
	i = ft_strlen(s) - 1;
	p_s = (char *)s;
	if (ch == 0)
	{
		return (&p_s[ft_strlen(p_s)]);
	}
	while (i >= 0)
	{
		if ((unsigned)p_s[i] == ch)
			return (&p_s[i]);
		else
			i--;
	}
	return (NULL);
}
