/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:49:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/17 13:16:00 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// baue ein char** aus map
// flood fill. kein 0 oder player darf ' ' oder '\n' oder '\0' bruehen (keine offene karte)

/*checks if all textures and colors are parsed. If so
it jumps over spaces and \n until it findes the line
where the map should start*/
void	prep_map_parse(t_data *data, char *line)
{
	int	i;

	if (data->color_c && data->color_f
		&& data->texture_e && data->texture_n
		&& data->texture_s && data->texture_w)
	{
		while (line)
		{
			i = 0;
			line = data->tmp_line;
			while (line[i] && line[i] == ' ')
				i++;
			if (line[i] && line[i] == '\n')
			{
				free(line);
				data->tmp_line = get_next_line(data->parsing_fd);
			}
			else if (line[i])
				parse_map(data, line);
		}
		clear_data(data, "Map is missing");
	}
}

void	parse_map(t_data *data, char *line)
{
	char	*tmp;
	char	*str_map;

	tmp = NULL;
	str_map = NULL;
	while (line)
	{
		line = data->tmp_line; 
		tmp = ft_strjoin(str_map, line);
		if (!tmp)
			clear_data(data, ERR_MALLOC);
		free(data->str_map);
		data->str_map = &tmp;
	}
}