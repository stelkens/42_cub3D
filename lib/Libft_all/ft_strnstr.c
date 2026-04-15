/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 12:12:42 by tstelken          #+#    #+#             */
/*   Updated: 2025/05/15 12:51:01 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!little[i])
		return ((char *) big);
	while (big[i])
	{
		while (big[i + j] == little[j] && i + j < len && little[j])
			j++;
		if (!little[j])
			return ((char *) &big[i]);
		else
		{
			j = 0;
			i++;
		}
	}
	return (NULL);
}
