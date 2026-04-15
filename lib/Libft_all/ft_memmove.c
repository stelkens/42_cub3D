/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 15:18:55 by tstelken          #+#    #+#             */
/*   Updated: 2025/05/30 11:04:33 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*tem;
	unsigned char	*p_dest;

	i = 0;
	p_dest = (unsigned char *)dest;
	tem = (unsigned char *)src;
	if (p_dest == tem || n == 0)
		return (dest);
	if (p_dest > tem)
		while (n-- > 0)
			p_dest[n] = tem[n];
	else
	{
		while (i < n)
		{
			p_dest[i] = tem[i];
			i++;
		}
	}
	return (dest);
}
