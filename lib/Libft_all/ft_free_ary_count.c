/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_ary_count.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 21:02:40 by tstelken          #+#    #+#             */
/*   Updated: 2025/10/08 15:50:39 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_ary_count(void **data, size_t count)
{
	size_t	i;

	i = 0;
	if (!data)
		return ;
	while (count > 0)
	{
		free(data[i++]);
		count--;
	}
	free(data);
	data = NULL;
}
