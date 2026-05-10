/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 09:25:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/05/10 16:52:36 by tstelken         ###   ########.fr       */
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
		clear_data(data, "Unknown character in map or double color\n");
	return (0);
}

int	found_p(t_data *data, char *line, int i, int found)
{
	while (*line)
	{
		if (ft_strchr("NEWS", *line))
		{
			if (found)
				clear_data(data, "Multiple Player in map\n");
			data->p_pos_i = i;
			return (1);
		}
		else
			++line;
	}
	return (0);
}

/*Flood fill from 0: checks if above, left, right or under a '0' is
a space or '\0' -> if so = error*/
void	is_open(t_data *data, char **map, int i, int j)
{
	if (map[i][j] == ' ' || !map[i][j])
		clear_data(data, ERR_MAP_LEAK);
	if (map[i][j] == '1' || map[i][j] == 'c')
		return ;
	map[i][j] = 'c';
	if (!map[i + 1] || i == 0)
		clear_data(data, ERR_MAP_LEAK);
	is_open(data, map, i + 1, j);
	is_open(data, map, i - 1, j);
	if (j + 1 == (int)ft_strlen(map[i]) || j == 0)
		clear_data(data, ERR_MAP_LEAK);
	is_open(data, map, i, j - 1);
	is_open(data, map, i, j + 1);
}
