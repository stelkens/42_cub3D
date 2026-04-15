/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_p.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:28:37 by tstelken          #+#    #+#             */
/*   Updated: 2025/06/16 15:46:24 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putstr_p(const char *str, int *count, int *i, int mode)
{
	int	j;

	j = 0;
	if (str == NULL)
	{
		write (1, "(null)", 6);
		*count += 6;
	}
	else
	{
		while (str[j] && str[j] != '%')
			write(1, &str[j++], 1);
		*count += j;
	}
	if (mode == 1)
		*i += j;
	else if (mode == 2)
		*i += 2;
}
