/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_three_ary.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 15:45:19 by tstelken          #+#    #+#             */
/*   Updated: 2025/10/08 15:56:33 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_free_three_ary(void ***data, size_t count_i)
{
	size_t	i;
	size_t	j;

	if (!data)
		return ;
	i = -1;
	while (++i < count_i)
	{
		if (data[i])
		{
			j = 0;
			while (data[i][j])
				free(data[i][j++]);
			free(data[i]);
		}
	}
	free(data);
	data = NULL;
}
