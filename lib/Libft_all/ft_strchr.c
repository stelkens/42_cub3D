/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 17:41:43 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/15 10:02:32 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	int				i;
	char			*p_s;
	unsigned char	ch;

	if (!s)
		return (NULL);
	i = 0;
	p_s = (char *)s;
	ch = (unsigned char) c;
	if (ch == 0)
		return (&p_s[ft_strlen(p_s)]);
	while (p_s[i])
	{
		if (p_s[i] == ch)
			return (&p_s[i]);
		else
			i++;
	}
	return (NULL);
}
