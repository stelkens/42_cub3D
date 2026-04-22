/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 09:25:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/22 16:03:18 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

/*returns 0 if line is empty. Returns 1 if line contains
allowed chars. Error if forbidden chars are in line*/
int	map_content(t_data *data, char *line)
{
	while (*line && (*line == ' ' || *line == '\n'))
		++line;
	if (!*line)
		return (0);
	while (*line && ft_strchr("10NEWS ", *line))
		++line;
	if (!*line || (*line && *line == '\n'))
		return (1);
	else
		clear_data(data, "Unknown character in map\n");
	return (0);
}

int	found_p(t_data *data, char *line, int i)
{
	while (*line)
	{
		if (ft_strchr("NEWS", *line))
		{
			if (data->p_pos_i)
				clear_data(data, "Multiple Player in map\n");
			data->p_pos_i = i;
			return (1);
		}
		else
			++line;
	}
	return (0);
}
