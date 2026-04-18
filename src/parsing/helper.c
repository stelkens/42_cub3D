/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 09:25:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/18 10:22:09 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

/*returns 0 if line is empty. Returns 1 if line contains
allowed chars. Error if other chars are in line*/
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
