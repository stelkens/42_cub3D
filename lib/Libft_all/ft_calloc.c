/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 14:08:29 by tstelken          #+#    #+#             */
/*   Updated: 2025/05/29 13:20:41 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*p;

	if ((nmemb != 0 && size > SIZE_MAX / nmemb))
	{
		return (NULL);
	}
	p = malloc (size * nmemb);
	if (p == NULL)
	{
		return (NULL);
	}
	if (size * nmemb == 0)
		return (p);
	else
	{
		ft_bzero (p, (nmemb * size));
		return (p);
	}
}
