/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoll.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 13:29:17 by tstelken          #+#    #+#             */
/*   Updated: 2025/12/01 13:32:31 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*atoi but for long long not int*/
long long	ft_atoll(const char *nptr)
{
	size_t		i;
	long long	num;
	long long	neg;

	i = 0;
	num = 0;
	neg = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == ' ')
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			neg = 1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		num = num * 10 + nptr[i] - '0';
		i++;
	}
	if (neg)
		return (-num);
	return (num);
}
