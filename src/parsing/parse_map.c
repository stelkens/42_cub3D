/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:49:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/18 16:38:57 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// baue ein char** aus map
// flood fill. kein 0 oder player darf ' ' oder '\n' oder '\0' bruehen (keine offene karte)

/*copies previews map parts and adds the new line
without the '\n' character to it*/
static void	extend_map(char **map, int count, char *line, t_data *data)
{
	char	**tmp;
	char	*new_line;
	int		i;

	tmp = malloc(sizeof(char *) * (count + 2));
	if (!tmp)
		clear_data(data, ERR_MALLOC);
	i = -1;
	while (++i < count)
		tmp[i] = map[i];
	new_line = ft_strchr(line, '\n');
	if (new_line)
		*new_line = '\0';
	tmp[i] = line;
	tmp [i + 1] = NULL;
	free(data->map);
	data->map = tmp;
}

/*if map is valid, copies line by line in data->map
so that the map is safed as char** without '\n' characters */
static void	parse_map(t_data *data)
{
	int		count;
	
	count = 0;
	while (data->tmp_line && map_content(data, data->tmp_line))
	{
		extend_map(data->map, count, data->tmp_line, data);
		count++;
		data->tmp_line = get_next_line(data->parsing_fd);
	}
	if (data->tmp_line)
		clear_data(data, "Empty line in map or line after map\n");
	data->finish_parsing = 1;
}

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
		while (line && !data->finish_parsing)
		{
			i = 0;
			while (line[i] && line[i] == ' ')
				i++;
			if (line[i] && line[i] == '\n')
			{
				free(line);
				data->tmp_line = get_next_line(data->parsing_fd);
				line = data->tmp_line;
			}
			else if (line[i])
				parse_map(data);
		}
		if (!data->finish_parsing)
			clear_data(data, "Map is missing\n");
	}
}
