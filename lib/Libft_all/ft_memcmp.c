/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 11:46:10 by tstelken          #+#    #+#             */
/*   Updated: 2025/05/15 12:06:22 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t			i;
	unsigned char	*p1;
	unsigned char	*p2;
	int				sum;

	i = 0;
	p1 = (unsigned char *) s1;
	p2 = (unsigned char *) s2;
	sum = 0;
	if (n == 0)
		return (sum);
	while (p1[i] == p2[i] && i < n - 1)
		i++;
	sum = p1[i] - p2[i];
	return (sum);
}
